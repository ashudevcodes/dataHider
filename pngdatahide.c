#include <assert.h>
#include <errno.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PNG_SIG_CAP 8

const uint8_t png_sig[PNG_SIG_CAP] = {137, 80, 78, 71, 13, 10, 26, 10};

void read_buffer_or_panic(FILE *file, uint8_t *buf, size_t buf_cap) {
  size_t n = fread(buf, buf_cap, 1, file);

  if (n != 1) {
    if (ferror(file)) {
      fprintf(stderr, "ERROR: could not read PNG Headers %s\n",
              strerror(errno));
      exit(1);
    } else if (feof(file)) {
      fprintf(stderr, "ERROR: could not read PNG Headers %s\n",
              strerror(errno));
      exit(1);
    }
    assert(0 && "unrechable");
  }
}

void print_buff(uint8_t *buf, size_t buf_cap) {

  for (size_t i = 0; i < buf_cap; ++i) {
    printf("%u ", buf[i]);
  }
  printf("\n");
}

int main(int argc, char *argv[]) {
  (void)argc;
  assert(argv != NULL);

  char *program = *argv++;

  if (*argv == NULL) {
    fprintf(stderr, "Usage: %s <input.png>\n", program);
    fprintf(stderr, "ERROR: no input file is provided\n");
    exit(1);
  }

  char *input_file_path = *argv++;

  printf("Inspected file is: %s \n", input_file_path);

  FILE *input_file = fopen(input_file_path, "rb");

  if (input_file == NULL) {
    fprintf(stderr, "ERROR: could not open file %s: %s\n", input_file_path,
            strerror(errno));
    exit(1);
  }
  uint8_t sig[PNG_SIG_CAP];

  read_buffer_or_panic(input_file, sig, PNG_SIG_CAP);
  print_buff(sig, PNG_SIG_CAP);
  if (memcmp(sig, png_sig, PNG_SIG_CAP) != 0) {
    fprintf(stderr, "ERROR: %s Not a valid PNG image\n", input_file_path);
    exit(1);
  }

  printf("%s is a valid PNG IMAGE\n", input_file_path);

  fclose(input_file);

  return 0;
}
