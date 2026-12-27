// The few SSE functions the synth uses, for ARM: two doubles or four floats side by side.
// With clang they are real vectors (NEON on arm64), elsewhere plain structs (only to check the results on a PC).
#pragma once
#if defined(__clang__)
typedef double __m128d __attribute__((vector_size(16)));
typedef float __m128 __attribute__((vector_size(16)));
#else
struct __m128d {
  double v[2];
  double operator[](int i) const { return v[i]; }
};
struct __m128 {
  float v[4];
  float operator[](int i) const { return v[i]; }
};
inline __m128d operator+(__m128d a, __m128d b) { return {a[0] + b[0], a[1] + b[1]}; }
inline __m128d operator-(__m128d a, __m128d b) { return {a[0] - b[0], a[1] - b[1]}; }
inline __m128d operator*(__m128d a, __m128d b) { return {a[0] * b[0], a[1] * b[1]}; }
inline __m128 operator+(__m128 a, __m128 b) { return {a[0] + b[0], a[1] + b[1], a[2] + b[2], a[3] + b[3]}; }
inline __m128 operator*(__m128 a, __m128 b) { return {a[0] * b[0], a[1] * b[1], a[2] * b[2], a[3] * b[3]}; }
#endif

inline __m128d _mm_add_pd(__m128d a, __m128d b) { return a + b; }
inline __m128d _mm_sub_pd(__m128d a, __m128d b) { return a - b; }
inline __m128d _mm_mul_pd(__m128d a, __m128d b) { return a * b; }
inline __m128d _mm_add_sd(__m128d a, __m128d b) { return __m128d{a[0] + b[0], a[1]}; }
inline __m128d _mm_set_pd(double hi, double lo) { return __m128d{lo, hi}; }
inline __m128d _mm_set1_pd(double x) { return __m128d{x, x}; }
inline __m128d _mm_set_sd(double x) { return __m128d{x, 0}; }
inline __m128d _mm_setzero_pd() { return __m128d{0, 0}; }
inline __m128d _mm_loadu_pd(const double* p) { return __m128d{p[0], p[1]}; }
inline __m128d _mm_load_sd(const double* p) { return __m128d{p[0], 0}; }
inline void _mm_storeu_pd(double* p, __m128d a) { p[0] = a[0]; p[1] = a[1]; }
inline void _mm_storel_pd(double* p, __m128d a) { *p = a[0]; }
inline void _mm_storeh_pd(double* p, __m128d a) { *p = a[1]; }
inline double _mm_cvtsd_f64(__m128d a) { return a[0]; }
inline __m128d _mm_unpacklo_pd(__m128d a, __m128d b) { return __m128d{a[0], b[0]}; }
inline __m128d _mm_unpackhi_pd(__m128d a, __m128d b) { return __m128d{a[1], b[1]}; }

inline __m128 _mm_add_ps(__m128 a, __m128 b) { return a + b; }
inline __m128 _mm_mul_ps(__m128 a, __m128 b) { return a * b; }
inline __m128 _mm_loadu_ps(const float* p) { return __m128{p[0], p[1], p[2], p[3]}; }
inline __m128 _mm_load_ps(const float* p) { return _mm_loadu_ps(p); }
inline __m128 _mm_movehl_ps(__m128 a, __m128 b) { return __m128{b[2], b[3], a[2], a[3]}; }
inline __m128d _mm_cvtps_pd(__m128 a) { return __m128d{double(a[0]), double(a[1])}; }

// denormals to zero: one bit of the floating point control register on ARM
#define _MM_FLUSH_ZERO_ON 1
#define _MM_DENORMALS_ZERO_ON 1
inline void _MM_SET_DENORMALS_ZERO_MODE(int) {}
inline void _MM_SET_FLUSH_ZERO_MODE(int) {
#if defined(__aarch64__)
  unsigned long long r;
  __asm__ volatile("mrs %0, fpcr" : "=r"(r));
  __asm__ volatile("msr fpcr, %0" : : "r"(r | (1ull << 24)));
#elif defined(__arm__)
  unsigned r;
  __asm__ volatile("vmrs %0, fpscr" : "=r"(r));
  __asm__ volatile("vmsr fpscr, %0" : : "r"(r | (1u << 24)));
#endif
}
