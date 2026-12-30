/*
 * My library for string
 * Author: David Gaspar <davidgaspar.dev@gmail.com>
 */
#include "bytekit.h"

#include <limits.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

// Get argument length
unsigned int length(cbytes_t arg) {
  const byte_t* ptr = arg;
  while (*ptr) ++ptr;
  return (unsigned int)(ptr - arg);
}

// Check that the values of two string (bytes_t ) are equal.
byte_t equal(cbytes_t bytes_1, cbytes_t bytes_2) {
  unsigned int bytes_1_length = length(bytes_1);
  unsigned int bytes_2_length = length(bytes_2);

  if (bytes_1_length != bytes_2_length) {
    return false;
  }

  for (int i = 0; i < bytes_1_length; i++) {
    if (bytes_1[i] != bytes_2[i]) return false;
  }
  return true;
}

// Copy data from the source argument to the target argument
//
// Impotant: destination needs to be declared as "byte_t [n]", because if
// it is declared as "bytes_t ", it will not be possible to modify the data.
// bytes_t  is a literal string read-only declaration.
byte_t copy(cbytes_t source, bytes_t destination,
            unsigned long sizeof_destination) {
  unsigned int source_length = length(source);

  if (source_length > sizeof_destination) {
    return -1;
  }

  for (int i = 0; i < source_length; i++) {
    destination[i] = source[i];
  }

  destination[source_length] = '\0';

  return 1;
}

// subcopy method
// if the function returns -1 it means that the start_index variable is greater
// than the end_index variable.
byte_t subcopy(cbytes_t src, unsigned int start_index, unsigned int end_index,
               bytes_t dest, unsigned long sizeof_dest) {
  // Check if the initial index exceeds the final index.
  if (start_index > end_index) {
    return -1;
  }

  // Check if the index exceeds the length of the string to be copied (source).
  // If it exceeds, update index to the last index of the string to be copied.
  unsigned int src_length = length(src);
  if (end_index >= src_length) {
    end_index = (src_length - 1);
  }

  // Check if the index exceeds the length of the string to be pasted
  // (destination). If it exceeds, update index to the last index of the string
  // to be pasted. if(end_index >= sizeof_dest) end_index = (sizeof_dest - 1);

  // calculation of total length of final string (destination).
  unsigned int dest_length = (end_index + 1) - start_index;

  if (dest_length > sizeof_dest) dest_length = sizeof_dest;

  for (int i = 0; i < dest_length; i++) dest[i] = *(src + start_index + i);

  dest[dest_length] = '\0';

  return 1;
}

byte_t subcopy_len(cbytes_t src, unsigned int dest_len, bytes_t dest,
                   unsigned long sizeof_dest) {
  return subcopy(src, 0, (dest_len - 1), dest, sizeof_dest);
}

byte_t subcopy_index_len(cbytes_t src, unsigned int start_index,
                         unsigned int dest_len, bytes_t dest,
                         unsigned long sizeof_dest) {
  return subcopy(src, start_index, ((start_index + dest_len) - 1), dest,
                 sizeof_dest);
}

// Return the first byte offset, or zero for an empty fragment. Return -1 for
// NULL inputs, no match, an offset beyond INT_MAX, or an LPS table that
// cannot be represented or allocated.
int index_of(cbytes_t target, cbytes_t fragment) {
  if (!target || !fragment) return -1;
  if (!*fragment) return 0;

  const size_t target_len = strlen(target);
  const size_t fragment_len = strlen(fragment);
  if (fragment_len > target_len) return -1;
  if (fragment_len == target_len) {
    return memcmp(target, fragment, fragment_len) == 0 ? 0 : -1;
  }

  unsigned int stack_lps[256];
  unsigned int* lps = stack_lps;
  if (fragment_len > sizeof(stack_lps) / sizeof(stack_lps[0])) {
    if (fragment_len > UINT_MAX || fragment_len > SIZE_MAX / sizeof(*lps)) {
      return -1;
    }
    lps = malloc(fragment_len * sizeof(*lps));
    if (!lps) return -1;
  }

  // KMP stores the longest proper prefix-suffix length of fragment[0..i].
  lps[0] = 0;
  unsigned int prefix_len = 0;
  for (size_t i = 1; i < fragment_len; i++) {
    while (prefix_len > 0 && fragment[i] != fragment[prefix_len]) {
      prefix_len = lps[prefix_len - 1];
    }
    if (fragment[i] == fragment[prefix_len]) prefix_len++;
    lps[i] = prefix_len;
  }

  // On mismatch, reuse the longest matching prefix without rewinding i.
  int result = -1;
  size_t matched = 0;
  for (size_t i = 0; i < target_len; i++) {
    while (matched > 0 && target[i] != fragment[matched]) {
      matched = lps[matched - 1];
    }
    if (target[i] == fragment[matched]) matched++;
    if (matched == fragment_len) {
      const size_t start = i + 1 - matched;
      if (start <= INT_MAX) result = (int)start;
      break;
    }
  }

  if (lps != stack_lps) free(lps);
  return result;
}
