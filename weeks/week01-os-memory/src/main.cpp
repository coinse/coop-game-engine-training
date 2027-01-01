#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <unistd.h>

using namespace std;

constexpr size_t size = 8;

void insertion_sort(int *arr, size_t n) {
  int key;
  printf("Key: %p\n", static_cast<void *>(&key));
  for (size_t i = 1; i < n; i++) {
    key = arr[i];
    size_t j = i;

    while (j > 0 && arr[j - 1] > key) {
      arr[j] = arr[j - 1];
      --j;
    }

    arr[j] = key;
  }
}

void print_array(const char *label, const int *arr, size_t n) {
  printf("%s:", label);
  for (size_t i = 0; i < n; ++i) {
    printf(" %d", arr[i]);
  }
  printf("\n");
}

void print_addr(const char *name, size_t addr, size_t page_size) {
  printf("%s\tVA: 0x%zx, VPN: 0x%zx, PO: 0x%zx\n", name, addr,
         addr / page_size, addr % page_size);
}

int main() {
  const size_t page_size = getpagesize();
  const size_t allocation_size = 2 * page_size;

  // Task A
  int original[] = {7, 3, 9, 1, 5, 3, 8, 2};

  int *copy = static_cast<int *>(malloc(allocation_size));
  if (!copy) {
    perror("malloc");
    return EXIT_FAILURE;
  }
  memcpy(copy, original, sizeof(original));

  print_array("Before", copy, size);
  insertion_sort(copy, size);
  print_array("After", copy, size);

  printf("Original: %p\n", static_cast<void *>(original));
  printf("Pointer (&copy): %p\n", static_cast<void *>(&copy));
  printf("Copied (copy): %p\n", static_cast<void *>(copy));
  printf("Function: %p\n", reinterpret_cast<void *>(&insertion_sort));

  // Task B
  printf("Page size: %zu bytes\n", page_size);
  printf("Allocation size (copy): %zu bytes\n", allocation_size);

  // A two-page allocation contains a full page starting at the next boundary.
  const size_t base = reinterpret_cast<size_t>(copy);
  const size_t boundary = base - base % page_size + page_size;
  print_addr("addr_1", boundary + 1, page_size);
  print_addr("addr_2", boundary + 2, page_size);
  print_addr("before", boundary - 1, page_size);
  print_addr("after", boundary, page_size);

  const pid_t pid = getpid();
  printf("PID: %d\n", pid);
  printf("Run cat /proc/%d/maps in another terminal, then press Enter.\n", pid);
  fflush(stdout);
  getchar();

  free(copy);

  return 0;
}
