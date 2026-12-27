// Sound output on Windows: XAudio2 2.9 (part of Windows 10/11) on a thread of its own, beside the game's DirectSound.
#include "audio.h"

#include <windows.h>
#include <xaudio2.h>

#include <atomic>

#include "grw/dsp.h"

namespace re {

namespace {

constexpr int kBufBlocks = 4;         // one XAudio2 buffer = 4 blocks (10 ms)
constexpr int kQueued = 3;            // buffers kept queued (~30 ms)
constexpr int kBuffers = kQueued + 1;

AudioHooks g_hooks;
int g_sr = 48000;
double g_qpcFreq = 0;
std::atomic<bool> g_running{false};

void Log(const char* msg) {
  if (g_hooks.log) g_hooks.log("%s", msg);
}

struct VoiceCb : IXAudio2VoiceCallback {
  HANDLE ev = CreateEventW(nullptr, FALSE, FALSE, nullptr);
  void STDMETHODCALLTYPE OnBufferEnd(void*) override { SetEvent(ev); }
  void STDMETHODCALLTYPE OnVoiceProcessingPassStart(UINT32) override {}
  void STDMETHODCALLTYPE OnVoiceProcessingPassEnd() override {}
  void STDMETHODCALLTYPE OnStreamEnd() override {}
  void STDMETHODCALLTYPE OnBufferStart(void*) override {}
  void STDMETHODCALLTYPE OnLoopEnd(void*) override {}
  void STDMETHODCALLTYPE OnVoiceError(void*, HRESULT) override { SetEvent(ev); }
};
struct EngineCb : IXAudio2EngineCallback {
  volatile LONG failed = 0;
  void STDMETHODCALLTYPE OnProcessingPassStart() override {}
  void STDMETHODCALLTYPE OnProcessingPassEnd() override {}
  void STDMETHODCALLTYPE OnCriticalError(HRESULT) override { InterlockedExchange(&failed, 1); }
};

using CreateFn = HRESULT(WINAPI*)(IXAudio2**, UINT32, XAUDIO2_PROCESSOR);

DWORD WINAPI AudioThread(LPVOID) {
  SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_TIME_CRITICAL);
  grw::flushDenormals();
  CoInitializeEx(nullptr, COINIT_MULTITHREADED);
  HMODULE dll = LoadLibraryW(L"xaudio2_9.dll");
  CreateFn create = dll ? reinterpret_cast<CreateFn>(GetProcAddress(dll, "XAudio2Create")) : nullptr;
  if (!create) {
    Log("XAudio2 2.9 not found (xaudio2_9.dll): no engine sound");
    return 0;
  }
  static float bufs[kBuffers][kAudioBlock * kBufBlocks * kAudioChannels];
  for (int attempt = 0;; attempt++) {
    IXAudio2* xa = nullptr;
    IXAudio2MasteringVoice* master = nullptr;
    IXAudio2SourceVoice* src = nullptr;
    VoiceCb vcb;
    EngineCb ecb;
    HRESULT hr = create(&xa, 0, XAUDIO2_DEFAULT_PROCESSOR);
    if (SUCCEEDED(hr)) xa->RegisterForCallbacks(&ecb);
    if (SUCCEEDED(hr)) hr = xa->CreateMasteringVoice(&master, XAUDIO2_DEFAULT_CHANNELS, XAUDIO2_DEFAULT_SAMPLERATE, 0, nullptr, nullptr, AudioCategory_GameEffects);
    WAVEFORMATEX wf{};
    wf.wFormatTag = WAVE_FORMAT_IEEE_FLOAT;
    wf.nChannels = kAudioChannels;
    wf.nSamplesPerSec = DWORD(g_sr);
    wf.wBitsPerSample = 32;
    wf.nBlockAlign = WORD(kAudioChannels * 4);
    wf.nAvgBytesPerSec = wf.nSamplesPerSec * wf.nBlockAlign;
    if (SUCCEEDED(hr)) hr = xa->CreateSourceVoice(&src, &wf, 0, 2.0f, &vcb);
    if (SUCCEEDED(hr)) hr = src->Start();
    if (FAILED(hr)) {
      if (g_hooks.log && attempt < 3) g_hooks.log("XAudio2 start failed (0x%08X), retrying", unsigned(hr));
    } else {
      if (g_hooks.log) g_hooks.log("XAudio2 on, %d Hz, %d ms buffers", g_sr, kAudioBlock * kBufBlocks * 1000 / g_sr);
      g_running = true;
      int next = 0;
      while (!ecb.failed) {
        XAUDIO2_VOICE_STATE st;
        src->GetState(&st, XAUDIO2_VOICE_NOSAMPLESPLAYED);
        for (UINT32 q = st.BuffersQueued; q < UINT32(kQueued); q++) {
          float* b = bufs[next];
          AudioRender(b, kBufBlocks);
          XAUDIO2_BUFFER xb{};
          xb.AudioBytes = UINT32(sizeof(bufs[0]));
          xb.pAudioData = reinterpret_cast<const BYTE*>(b);
          src->SubmitSourceBuffer(&xb);
          next = (next + 1) % kBuffers;
        }
        WaitForSingleObject(vcb.ev, 20);
      }
      g_running = false;
      Log("XAudio2 lost the device: restarting");
    }
    if (src) src->DestroyVoice();
    if (master) master->DestroyVoice();
    if (xa) xa->Release();
    CloseHandle(vcb.ev);
    Sleep(attempt < 3 ? 500 : 3000);
  }
}

DWORD WINAPI BuildThread(LPVOID) {
  SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL);
  AudioBuildLoop();
}

}  // namespace

bool AudioStart(const std::vector<grw::CarSpec>* profiles, const AudioHooks& hooks, double volume, int sampleRate) {
  LARGE_INTEGER f;
  QueryPerformanceFrequency(&f);
  g_qpcFreq = double(f.QuadPart);
  g_hooks = hooks;
  g_sr = sampleRate;
  AudioSetup(profiles, hooks, volume, sampleRate);
  HANDLE th = CreateThread(nullptr, 0, &AudioThread, nullptr, 0, nullptr);
  if (!th) return false;
  CloseHandle(th);
  if (HANDLE b = CreateThread(nullptr, 0, &BuildThread, nullptr, 0, nullptr)) CloseHandle(b);
  return true;
}

bool AudioRunning() { return g_running; }

double AudioNow() {
  if (g_qpcFreq <= 0) return 0;
  LARGE_INTEGER c;
  QueryPerformanceCounter(&c);
  return double(c.QuadPart) / g_qpcFreq;
}

}  // namespace re
