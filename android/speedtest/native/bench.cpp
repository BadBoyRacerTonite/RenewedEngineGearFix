// Speed test of the RenewedEngine synth, no game needed: how much of one CPU core a car's sound takes.
//   bench <data dir>
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <memory>
#include <string>
#include <vector>
#if defined(__linux__)
#include <sched.h>
#endif

#include "catalog.h"
#include "render.h"
#include "grw/dsp.h"
#include "grw/engine_synth.h"

namespace {

constexpr int kRate = 48000, kBlock = 120;  // as the mod: 2.5 ms blocks, far cars at half the rate

double Now() {
  return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();
}
int Cpu() {
#if defined(__linux__)
  return sched_getcpu();
#else
  return -1;
#endif
}
void Quiet(const char*, ...) {}

struct Car {
  const grw::CarSpec* sp;
  std::unique_ptr<grw::EngineSynth> eng;
  std::unique_ptr<re::CarRender> mix;
  re::Pose pose;
  int n;       // frames a block
  double sr, t = 0;
  double sum = 0, peak = 0;
  bool bad = false;

  Car(const grw::CarSpec& s, bool light, double away) : sp(&s), n(light ? kBlock / 2 : kBlock), sr(light ? kRate / 2 : kRate) {
    eng = std::make_unique<grw::EngineSynth>(s, sr, 1234);
    mix = std::make_unique<re::CarRender>(sr);
    pose.exterior = true;
    pose.car = {0, 0, 0.5};
    pose.lis = {0, -away, 2.1};
    pose.src[0] = {0.45, -0.2, 2.2};
    pose.src[1] = {0, 0.2, -1.8};
    pose.src[2] = {0, 0.1, -1.3};
  }
  // a drive that repeats every 4 s: idle, full throttle up to the limiter, a lift, half throttle
  void block() {
    const double c = std::fmod(t, 4.0), idle = sp->idleRpm, red = sp->redlineRpm;
    grw::EngineParams p;
    if (c < 0.5) p.rpm = idle;
    else if (c < 2.5) p.rpm = idle + (red - idle) * (c - 0.5) / 2, p.throttle = p.load = 1;
    else if (c < 3.2) p.rpm = red - (red - idle) * 0.6 * (c - 2.5) / 0.7, p.load = -0.3;
    else p.rpm = idle + (red - idle) * 0.4, p.throttle = p.load = 0.5;
    p.gload = p.load;
    p.gear = std::min(4, int(sp->gears.size()) - 1);
    p.speed = 20;
    p.outRev = p.speed / sp->wheelRadius / (2 * grw::kPi);
    p.ambient = 20;
    float out[kBlock * 2];
    mix->render(*eng, p, pose, 0.6, out, n);
    for (int i = 0; i < n * 2; i++) {
      if (!std::isfinite(out[i])) bad = true;
      sum += double(out[i]) * out[i];
      peak = std::max(peak, double(std::fabs(out[i])));
    }
    t += double(n) / sr;
  }
};

struct Cost { double pct, worst; };
// share of a core over `seconds` of sound, and the slowest 50 ms of it
Cost Measure(Car& c, double seconds) {
  const int blocks = int(seconds * kRate / kBlock);
  double total = 0, part = 0, worst = 0;
  for (int i = 0; i < blocks; i++) {
    const double t0 = Now();
    c.block();
    const double d = Now() - t0;
    total += d;
    part += d;
    if (i % 20 == 19) worst = std::max(worst, part / 0.05), part = 0;
  }
  return {100 * total / (blocks * double(kBlock) / kRate), 100 * worst};
}

}  // namespace

int main(int argc, char** argv) {
  if (argc < 2) { printf("usage: bench <data dir>\n"); return 1; }
  setvbuf(stdout, nullptr, _IOLBF, 1024);
  grw::flushDenormals();
  const char* arch =
#if defined(__aarch64__)
      "arm64";
#elif defined(__arm__)
      "arm32";
#elif defined(__x86_64__) || defined(_M_X64)
      "x86-64";
#else
      "x86-32";
#endif
  const re::Catalog cat = re::LoadCatalog(argv[1], {}, {}, &Quiet);
  if (cat.vehicles.empty()) { printf("no car data in %s\n", argv[1]); return 1; }
  printf("[%s] %d cars\n", arch, int(cat.vehicles.size()));
  printf("%% of one core        near  worst    far\n");

  static const char* const kCars[][2] = {{"sultan", "flat-4 turbo"}, {"elegy", "inline-6 turbo"}, {"sabre", "V8"}, {"infernus", "V12"},
                                         {"zr350", "rotary turbo"}, {"linerun", "truck diesel"}, {"nrg500", "two-stroke bike"}};
  bool bad = false;
  double near = 0, far = 0, load = 0;
  int count = 0;
  for (const auto& k : kCars) {
    const auto it = cat.vehicles.find(k[0]);
    if (it == cat.vehicles.end()) continue;
    const grw::CarSpec& sp = cat.profiles[size_t(it->second.stock)];
    const double t0 = Now();
    Car a(sp, false, 6);
    load = std::max(load, Now() - t0);
    Car b(sp, true, 40);
    const Cost ca = Measure(a, 4), cb = Measure(b, 4);
    printf("%-18s %6.1f %6.1f %6.1f\n", k[1], ca.pct, ca.worst, cb.pct);
#if defined(BENCH_CHECK)  // to compare the sound between two builds
    printf("   rms %.6f peak %.6f | %.6f %.6f\n", std::sqrt(a.sum / (4 * kRate * 2)), a.peak, std::sqrt(b.sum / (4 * kRate)), b.peak);
#endif
    bad = bad || a.bad || b.bad;
    near += ca.pct;
    far += cb.pct;
    count++;
  }
  if (!count) return 1;
  near /= count;
  far /= count;
  printf("average            %6.1f        %6.1f\n", near, far);
  printf("engine start-up: %.0f ms at most\n", load * 1000);

  // 20 s without a break: does the phone slow down when it gets warm?
  const grw::CarSpec& v8 = cat.profiles[size_t(cat.vehicles.at("sabre").stock)];
  Car c(v8, false, 6);
  printf("20 s non-stop (V8):");
  double first = 0, last = 0;
  for (int k = 0; k < 4; k++) {
    const double t0 = Now();
    const double s0 = c.t;
    while (Now() - t0 < 5) c.block();
    last = 100 * (Now() - t0) / (c.t - s0);
    if (!k) first = last;
    printf(" %.1f", last);
    fflush(stdout);
  }
  printf(" %% (core %d)\n", Cpu());
  bad = bad || c.bad;

  // the mod keeps the sound under 55 % of a core
  const double slow = std::max(1.0, last / first);
  const int traffic = int(std::floor((55 - near * slow) / (far * slow)));
  if (near * slow > 100) printf("RESULT: too slow, even for one car\n");
  else if (traffic < 0) printf("RESULT: your car only, and it is tight\n");
  else printf("RESULT: your car + %d traffic cars\n", std::min(traffic, 12));
  if (bad) printf("ERROR: invalid sound\n");
  return bad ? 2 : 0;
}
