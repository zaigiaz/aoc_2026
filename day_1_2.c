#include <stdio.h>
#include "types.h"
#include <stdlib.h>

// get list of numbers, then find top 3 frequency of numbers

#define MAP_SIZE 1000
#define FIRST  0
#define SECOND 1
#define THIRD  2

void read_data(u16 * data);
static u16 line_count = 0;

typedef struct {
  u16 num;
  u16 freq;
} rank;

int main(void) {

  // all the numbers in one spot
  u16 * data = malloc(1987*sizeof(u16));  
  u16 * freq_map = malloc(1000*sizeof(u16));

  mem_zero(data);
  mem_zero(freq_map);
  read_data(data);

  // find frequencies
  for Range(0, line_count, i) {
    freq_map[data[i]] += 1;
  }
  
  rank top3[3] = {{0,999} ,{0,999}, {0,999}}; 
  for Range(0, MAP_SIZE, i) {
      u16 freq = freq_map[i];

      // skip if elem doesnt exist
      if(freq == 0)
	continue;

      if(freq < top3[FIRST].freq) {
	top3[THIRD] = top3[SECOND];
	top3[SECOND] = top3[FIRST];
	top3[FIRST] = (rank){i, freq};
	continue;
      }
      
      else if(freq < top3[SECOND].freq) {
	top3[THIRD] = top3[SECOND];
	top3[SECOND] = (rank){i, freq};
	continue;
      }

      else if(freq < top3[THIRD].freq) {
	top3[THIRD] = (rank){i, freq};
	continue;
      }
    }

  printf("first: %u, second: %u, third: %u\n", top3[FIRST].num, top3[SECOND].num, top3[THIRD].num);
  printf("final answer: %u", (u64)(top3[FIRST].num * top3[SECOND].num * top3[THIRD].num));
}

// read the data from the file and put into data array
void read_data(u16 * data) {
  char line[16];
  FILE *file = fopen("data/day_1.dat", "r");
  if(file == NULL) return;

  while(fgets(line, sizeof(line), file) != NULL) {
    data[line_count] = atoi(line);
    ++line_count;
  }
  fclose(file);
}
