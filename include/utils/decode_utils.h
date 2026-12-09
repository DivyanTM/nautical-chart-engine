#ifndef DECODE_UTILS_H
#define DECODE_UTILS_H

#include "domain/field_definition.h"
#include "domain/leader.h"
#include "domain/record.h"
#include "domain/subfield_definition.h"
#include "iso8211/ddr_parser.h"
#include "iso8211/leader_parser.h"
#include "iso8211/record_reader.h"

#include "iso8211/sub_field_definition_parser.h"

#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>

int read_exact(int fd, char *buffer, size_t size);
int read_raw_record(int fd, off_t offset, char **raw, size_t *raw_size);
void print_leader(const iso8211_leader *leader);
void print_directory(const iso8211_record *record);
void print_field_area(const iso8211_record *record);
void print_field_definition_table(const iso8211_field_definition_table *table);
int process_record(int fd, off_t offset, const char *label,
                   iso8211_record *record);

#endif
