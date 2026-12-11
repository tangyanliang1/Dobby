#pragma once

#include <stddef.h>
#include <stdint.h>
#include <sys/mman.h>
#include <sys/types.h>
#include <unistd.h>

#include "pac_kit.h"

#include "PlatformUnifiedInterface/platform.h"

#if defined(__arm64e__) && __has_feature(ptrauth_calls)
#include <ptrauth.h>
#endif

namespace features {

template <typename T> inline T arm_thumb_fix_addr(T &addr) {
#if defined(__arm__) || defined(__aarch64__)
  addr = (T)((uintptr_t)addr & ~1);
#endif
  return addr;
}

namespace apple {
template <typename T> inline T arm64e_pac_strip(T &addr) {
  return pac_strip(addr);
}

template <typename T> inline T arm64e_pac_sign(T &addr) {
  return pac_sign(addr);
}

template <typename T> inline T arm64e_pac_strip_and_sign(T &addr) {
  return pac_strip_and_sign(addr);
}
} // namespace apple

namespace android {
/* fork fix (2026-12-11, ys_rl): this header is pulled in via
 * platform.h -> dobby/common.h BEFORE OSMemory is declared in platform.h
 * (circular include order), so the original OSMemory-based body does not
 * compile on NDK r26. Self-contained equivalent: page-align and mprotect
 * R|X, which is exactly kReadExecute (kRead | kExecute). */
inline void make_memory_readable(void *address, size_t size) {
#if defined(ANDROID)
  long page_size = sysconf(_SC_PAGESIZE);
  if (page_size <= 0 || address == nullptr) {
    return;
  }
  uintptr_t start = ((uintptr_t)address / (uintptr_t)page_size) * (uintptr_t)page_size;
  uintptr_t end =
      ((uintptr_t)address + size + (uintptr_t)page_size - 1) / (uintptr_t)page_size * (uintptr_t)page_size;
  mprotect((void *)start, (size_t)(end - start), PROT_READ | PROT_EXEC);
#endif
}
} // namespace android
} // namespace features