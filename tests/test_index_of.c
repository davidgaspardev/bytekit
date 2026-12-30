#include <bytekit.h>
#include <string.h>

#include "utils/log.c"

static int assert_index_of(const char* label, cbytes_t target,
                           cbytes_t fragment, int expected) {
  int actual = index_of(target, fragment);
  if (actual != expected) {
    log_err("%s failed: expected %d, got %d", label, expected, actual);
    return 1;
  }
  log_ok("%s passed (index=%d)", label, actual);
  return 0;
}

int test_index_of(void) {
  log_title("TESTING INDEX_OF FUNCTION (KMP)");

  static const struct {
    const char* label;
    cbytes_t target;
    cbytes_t fragment;
    int expected;
  } cases[] = {
      {"NULL target", NULL, "a", -1},
      {"NULL fragment", "a", NULL, -1},
      {"Both NULL", NULL, NULL, -1},
      {"NULL target with empty fragment", NULL, "", -1},
      {"Empty fragment", "abc", "", 0},
      {"Both empty", "", "", 0},
      {"Empty target", "", "a", -1},
      {"Longer fragment", "hi", "hello", -1},
      {"Exact match", "bytekit", "bytekit", 0},
      {"Equal length mismatch", "bytekit", "bytekiT", -1},
      {"Prefix", "Hello, World!", "Hello", 0},
      {"Middle", "davidgaspardev", "gas", 5},
      {"Suffix", "Hello, World!", "World!", 7},
      {"Not found", "Hello, World!", "xyz", -1},
      {"Single byte", "abcdef", "f", 5},
      {"First of multiple matches", "xabababa", "aba", 1},
      {"Overlapping prefixes", "ABABDABACDABABCABAB", "ABABCABAB", 10},
      {"Repeated bytes", "aaaaaab", "aaab", 3},
      {"Partial match at end", "ababa", "abac", -1},
  };
  for (size_t i = 0; i < sizeof(cases) / sizeof(cases[0]); i++) {
    if (assert_index_of(cases[i].label, cases[i].target, cases[i].fragment,
                        cases[i].expected))
      return 1;
  }

  // Force repeated fallback on both sides of the 256-entry stack limit.
  enum { target_len = 20000, max_len = 400 };
  const size_t lengths[] = {255, 256, 257, max_len};
  char target[target_len + 1];
  char fragment[max_len + 1];
  memset(target, 'a', target_len);
  target[target_len - 1] = 'b';
  target[target_len] = '\0';

  for (size_t i = 0; i < sizeof(lengths) / sizeof(lengths[0]); i++) {
    const size_t len = lengths[i];
    log_info("Testing a %zu-byte fragment", len);
    memset(fragment, 'a', len);
    fragment[len - 1] = 'b';
    fragment[len] = '\0';
    if (assert_index_of("Repeated suffix", target, fragment,
                        (int)(target_len - len)))
      return 1;

    fragment[len - 1] = 'c';
    if (assert_index_of("Repeated miss", target, fragment, -1)) return 1;
  }
  return 0;
}

#ifdef TEST_INDEX_OF
int main(void) { return test_index_of(); }
#endif
