
#include <errno.h>
#include <fcntl.h>
#include <inttypes.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "domain/field_definition.h"
#include "domain/leader.h"
#include "domain/record.h"
#include "domain/subfield_definition.h"
#include "iso8211/ddr_parser.h"
#include "iso8211/leader_parser.h"
#include "iso8211/record_reader.h"
#include "utils/decode_utils.h"

#include "iso8211/sub_field_definition_parser.h"

#define LEADER_SIZE 24

int main(void) {
  printf("ISO8211 PARSER\n");

  // Stage 1: Open the ENC file.
  int file_fd = open("../data/enc/IN43001A.000", O_RDONLY);

  if (file_fd == -1) {
    fprintf(stderr, "Failed to open file: %s\n", strerror(errno));
    return EXIT_FAILURE;
  }

  // Stage 2: Read and parse the DDR record.
  // The DDR is the first record and contains the field definitions.
  char *ddr_raw = NULL;
  size_t ddr_size = 0;

  if (read_raw_record(file_fd, 0, &ddr_raw, &ddr_size) != 0) {
    fprintf(stderr, "Failed to read DDR\n");
    close(file_fd);
    return EXIT_FAILURE;
  }

  iso8211_record ddr_record = {0};

  if (iso8211_parse_record(ddr_raw, ddr_size, &ddr_record) != 0) {
    fprintf(stderr, "Failed to parse DDR\n");
    free(ddr_raw);
    close(file_fd);
    return EXIT_FAILURE;
  }

  // Stage 3: Determine where the first Data Record begins.
  off_t first_dr_offset = (off_t)ddr_record.leader.record_length;

  printf("\nDDR record length: %u\n", ddr_record.leader.record_length);

  printf("\n========== DDR ==========\n");
  print_leader(&ddr_record.leader);
  print_directory(&ddr_record);
  print_field_area(&ddr_record);

  // Stage 4: Extract the field definitions from the DDR.
  iso8211_field_definition_table table = {0};

  if (iso8211_parse_ddr(&ddr_record, &table) != 0) {
    fprintf(stderr, "DDR parsing failed\n");

    iso8211_free_ddr(&table);
    iso8211_free_record(&ddr_record);
    free(ddr_raw);
    close(file_fd);

    return EXIT_FAILURE;
  }

  print_field_definition_table(&table);

  // Stage 5: Read and parse the first Data Record.
  iso8211_record dr_record = {0};

  if (process_record(file_fd, first_dr_offset, "FIRST DATA RECORD",
                     &dr_record) != 0) {
    iso8211_free_ddr(&table);
    iso8211_free_record(&ddr_record);
    free(ddr_raw);
    close(file_fd);
    return EXIT_FAILURE;
  }

  // Stage 6: Parse the subfield definitions for a DDR field.
  iso8211_subfield_definition *subfield_definitions = NULL;
  size_t subfield_count = 0;

  int sub_field_defintion_parse_status = iso8211_parse_subfield_definition(
      &table.definitions[1], &subfield_definitions, &subfield_count);

  printf("\nSubfield parsing status : %d\n", sub_field_defintion_parse_status);

  if (sub_field_defintion_parse_status == 0) {
    for (size_t i = 0; i < subfield_count; i++) {
      iso8211_subfield_definition definition = subfield_definitions[i];

      printf("name: %s\tformat type : %c \twidth: %zu\n", definition.name,
             definition.format_type, definition.width);
    }
  }

  // Stage 7: Release allocated memory and close the file.
  iso8211_free_ddr(&table);
  iso8211_free_record(&ddr_record);
  iso8211_free_subfield_definitions(&subfield_definitions, subfield_count);
  iso8211_free_record(&dr_record);
  free(ddr_raw);

  close(file_fd);

  return EXIT_SUCCESS;
}
