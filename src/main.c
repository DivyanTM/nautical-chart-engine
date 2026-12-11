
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

  // Stage 6: Match each DR field with its DDR definition.
  for (size_t i = 0; i < dr_record.directory_count; i++) {
    const char *dr_tag = dr_record.directory[i].tag;

    for (size_t j = 0; j < table.count; j++) {
      if (strcmp(dr_tag, table.definitions[j].tag) == 0) {
        printf("DR field: %s -> %s\n", dr_tag, table.definitions[j].field_name);
        break;
      }
    }
  }

  // Stage 7: Parse the subfield definitions for a DDR field.

  for (size_t i = 0; i < table.count; i++) {
    int sub_field_defintion_parse_status =
        iso8211_parse_subfield_definition(&table.definitions[i]);
    //
    // printf("\nSubfield parsing status : %d\n",
    //        sub_field_defintion_parse_status);

    printf("============= %s - %zu - STATUS [%d] ============\n",
           table.definitions[i].tag,
           table.definitions[i].subfield_definition_count,
           sub_field_defintion_parse_status);
    if (sub_field_defintion_parse_status == 0) {
      for (size_t j = 0; j < table.definitions[i].subfield_definition_count;
           j++) {
        iso8211_subfield_definition *definition =
            &table.definitions[i].subfield_definitions[j];

        printf("name: %s\tformat type : %c \twidth: %zu\n", definition->name,
               definition->format_type, definition->width);
      }
    }
  }

  // Stage 8: Read DSSI data record
  for (size_t i = 0; i < dr_record.directory_count; i++) {
    if (strcmp(dr_record.directory[i].tag, "DSSI") == 0) {
      size_t position = dr_record.directory[i].field_position;
      size_t length = dr_record.directory[i].field_length;

      const uint8_t *dssi_data = dr_record.field_area + position;
      printf("\nDSSI RAW DATA (%zu bytes):\n", length);

      for (size_t j = 0; j < length; j++) {
        printf("%02X ", dssi_data[j]);
      }

      printf("\n");
      break;
    }
  }

  // Stage 9: Release allocated memory and close the file.
  for (size_t i = 0; i < table.count; i++) {
    iso8211_free_subfield_definitions(&table.definitions[i]);
  }
  iso8211_free_ddr(&table);
  iso8211_free_record(&ddr_record);
  iso8211_free_record(&dr_record);
  free(ddr_raw);

  close(file_fd);

  return EXIT_SUCCESS;
}
