// An engine whose sound comes from its gas alone. Every cylinder (or face of a rotor) is a mass of gas between ports; every
// pipe, box, silencer, filter and catalytic converter between it and the open air is there with its own size; what is heard
// is the air that leaves the tail pipe and enters the intake's mouth, in pascals at one metre. No tone curve and no note of
// its own: a car sounds like its sheet. Asked for by the sheet ("detail" "gas"); the others play on pipes.h.
#pragma once
#include <cstdint>
#include <string>
#include <vector>

#include "pipes.h"

namespace grw {

struct GasSpec {
  // the cylinders
  std::vector<double> fire;   // per cylinder, in firing order: its firing top dead centre (degrees of a cycle)
  std::vector<int> number;    // per cylinder: its place along the engine (0..)
  std::vector<int> col;       // per cylinder (a rotary: per rotor): the collector it blows into (0, 1)
  double bore = 86, stroke = 86, cr = 10, rod = 3.4;     // mm; rod: its length over the crank's radius
  double cam[2][4] = {{4, 44, 44, 8}, {4, 44, 44, 8}};  // as in PipeSpec
  bool highCam = false;
  double phaser = 0, ai = 0.26, burn = 46, idle = 850, red = 7000;
  double ports = 1;           // the valves' and ports' area against the maker's
  double spark = 0;           // degrees sooner than the maker's, under load
  double pedal = 1.7;         // how the throttle follows the pedal: 1 = opens with it, 1.7 = lags behind it
  // a rotary: the volume a face sweeps (m3), and when its ports open and shut (degrees of the shaft after its firing top)
  bool rotary = false, sidePort = false;
  double chamber = 654e-6, port[4] = {195, 588, 572, 860};
  // the intake (m, mm)
  double run[2] = {0.3, 45}, plenum[2] = {0.3, 80}, tb = 60, duct[2] = {0.5, 65}, airbox[2] = {0.3, 160}, snorkel[2] = {0.3, 60};
  bool itb = false, cone = false;  // a throttle per cylinder; an open cone filter instead of the box and its snorkel
  bool turbo = false;
  double turbine = 3.5e-4;    // m2: the throats of all the turbines
  // the exhaust (m, mm)
  std::vector<double> pri;    // each runner
  double priD = 42, sec[2] = {0.4, 55}, dump[2] = {0, 60};  // after each collector; after the two of them met
  struct El { char kind = 'p'; double len = 0.4, d = 60; std::string type; double wool = 0; };  // p pipe, c catalytic converter, r resonator, m silencer
  // (wool: how hard the packing around its pierced tube is to blow through, kPa s/m2 a metre: 5 loose, 20 tight. 0: not told)
  std::vector<El> line;
  int lines = 1;              // whole lines, side by side
  double cross = 0;           // what the two share (an H or X pipe)
  int tips = 1;               // of all the lines
  double tip[2] = {0.2, 50};
  double mech = 1, tick = 1;  // the block's and the valves' own noise
  double own[16] = {};        // 0..1: this car's small differences
};

class GasEngine : public EngineModel {
 public:
  void init(const GasSpec& s, double sampleRate, uint32_t seed);
  void charge(int c, double heat, bool lights) override { heat_[size_t(c)] = heat; lit_[size_t(c)] = lights; }
  void control(const PipeCtl& c) override { ctl_ = c; }
  void sample(double& ex, double& in, double& mech) override;
  double burnt(int c) const override { return burning_[size_t(c)] ? left_[size_t(c)] : fb_[size_t(c)]; }
  double tipSpeed() const override;
  /** tests: 'e', 'i' or 'm' lets the exhaust, the intake or the block through alone */
  static inline char testOnly = 0;

 private:
  // a pipe: two waves, one each way. A crest runs faster than its trough, the flow carries both, the wall rubs
  struct Tube {
    double L = 1, S = 1e-3, c = 500, Z = 1, Y = 1, rho = 0.6, vol = 1.7, na = 2, nb = 2;  // Y: 1 / Z, vol: 1 / rho
    double g = 1, h = 0, k = 1;             // the wall's losses: the lows', what more of the highs
    double oa = 0, ob = 0, wa = 0, wb = 0;  // the waves that arrive (a: away from the engine), those that leave
    void init(double len, double mm, double sr);
    void set(double T, double M, double sr);
  };
  // where two pipes meet: the jet of a sudden change of width, a filter or a brick, small holes into a box around the pipe
  struct Joint {
    double kf = 0, kb = 0, r = 0;       // loss each way (over the density), resistance
    double hole = 0, room = 0, pc = 0, slug = 0, q = 0;  // the holes' conductance, the box's stiffness and pressure, the weight and flow in the holes
    double w = 0, G = 0, D = 0;         // (the holes' constants)
    double wool = 0, r1 = 0, r2 = 0, len = 0, thru = 0, k1 = 0, k2 = 0, deep = 0, on1 = 0, on2 = 0;
    // (the packing: its resistance, the tube's and the shell's radius; the flow from its first layer to the rest, their
    // stiffness, the pressure deep in it, and the flow along each layer to the next piece)
    double M = 0, n0 = 0, n = 0, nk = 0.2, ng = 1, S = 1e-3;
  };
  struct Mode { double b1 = 0, b2 = 0, g = 0, y1 = 0, y2 = 0; std::vector<double> at; };  // the block's own

  double rnd();
  double breath(Joint& j) { j.n0 += (rnd() - j.n0) * j.nk; j.n += (j.n0 - j.n) * j.nk; return j.n * j.ng; }
  void meet(Tube& A, Tube& B, Joint& j);
  double mouth(Tube& t, Joint& j, double& lp, double k);
  void block();
  void gather();
  void settle();
  void read();
  void write();
  void step();
  double cylinders();
  double rotors();
  void valves(size_t c, size_t ex, size_t in, double ae, double ai, double V, double g, double& p, double& T, double& m, double& fb);
  void exhaust();
  void intake();

  GasSpec s_;
  PipeCtl ctl_;
  double fs_ = 96000, dt_ = 1 / 96000.0;
  int over_ = 2, blk_ = 0, slowT_ = 0, n_ = 4, np_ = 4, nc_ = 1, deg_ = 1440;
  uint32_t seed_ = 1;
  double cyc_ = 720, Ap_ = 0, Vs_ = 0, Vd_ = 0, Vc_ = 0, tEO_ = 130, At_ = 3e-3;
  std::vector<float> tV_, tdV_, camI_[2], camE_[2];
  std::vector<double> p_, V_, m_, fb_, mf_, th_, back_, bS_, bD_, bX_, Q_, heat_, left_, late_, mS_, fEx_, fIn_, dp_;
  std::vector<char> burning_, lit_, half_;
  std::vector<Joint> vE_, vI_;  // the ports' own jets
  double theta_ = 0, thr_ = 0, pc_ = 0, phase_ = 0, ierr_ = 0, isum_ = 0, phi_ = 1, idleSpark_ = 0, exT_ = 800, Mm_ = 0, Mi_ = 0;
  double tqAcc_ = 0, tqMean_ = 0, tqLast_ = 0;
  int tqN_ = 0;
  // all the pipes' ends, two a pipe: the delays, the losses, the waves on their way
  std::vector<Tube*> all_;
  std::vector<float> eN_, eD_, eX_, eL_, eG_, eH_, eK_, eO_, wave_;
  std::vector<int> eAt_, eMask_;
  int now_ = 0;
  // exhaust: runners, what follows each collector, then the line(s) piece by piece
  std::vector<Tube> pri_, sec_, ln_[2];
  std::vector<Joint> jPri_, jSec_, jl_[2], jTip_;
  size_t cross_ = 0;
  double paEx_ = 0, paIn_ = 0;  // the pressures at one metre, before the ear (Pa)
  double tipLp_[2] = {}, tipK_ = 0.3, tipM_[2] = {}, beam_ = 1, beamIn_ = 1;
  std::vector<float> late2_;
  int late2I_ = 0;
  // intake: runners, the plenum (one node every cylinder or pair), the throttle, the duct, the box and its filter, the mouth
  std::vector<Tube> run_, pl_, in_;
  std::vector<Joint> jRun_, jIn_;
  std::vector<int> node_;
  std::vector<double> nodeP_;
  Joint jThr_, jMouth_;
  size_t fan_ = 0;  // the joint of in_ where the compressor sits
  double inLp_ = 0, inK_ = 0.3, inM_ = 0, fanR_ = 0;
  // the block
  std::vector<Mode> modes_;
  std::vector<double> hit_, thud_;  // per cylinder: a valve just shut, and the block's answer
  double hitK_ = 0.2, hitD_ = 0.01;
  // the way out: half the rate, the ear
  double hb_[3][16] = {};
  double ear_ = 0, earG_ = 1, earGi_ = 0, earA_ = 2e-4, earR_ = 5e-5, hpE_[3] = {}, hpK_ = 0.002, earH_ = 0, earHk_ = 0.01, tAmb_ = 293;
  double bay_[2] = {}, bayK_ = 0.05, low_[3] = {}, lowK_ = 0.01, lowG_ = 1, lowGi_ = 0;
  int earN_ = 0;
};

}  // namespace grw
