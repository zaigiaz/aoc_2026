#include <stdio.h>
#include "types.h"

u8* read_data();
static u8 get_string_distance(u8 pos);

int main(void) {
  u8 * input_data = read_data();
  string program = (string){.data = input_data, .len=strlen(input_data)};
  string key = string("roygbv");

  u16 key_iter=0, program_iter=0;
  u32 distance_traveled = 0;
  while(program_iter < program.len) {
    
    if(key.data[key_iter] == program.data[program_iter]) {
      distance_traveled += get_string_distance(program.data[program_iter]);
      ++key_iter;
    }

    if(key_iter >= key.len) key_iter = 0;
    ++program_iter;
  }
  printf("total distance traveled: %u", key.len);
}

static u8 get_string_distance(u8 pos) {  
  static const u8 pos_ring[256] = {
    ['r'] = 1,
    ['o'] = 2,
    ['y'] = 3,
    ['g'] = 4,
    ['b'] = 5,
    ['v'] = 6
  };

  static char prev = 1;
  u8 current = pos_ring[pos];  
  if(current == 0) return 0;

  u8 distance = (current >= prev) 
    ? current - prev
    : (6 - prev) + current;
  
  prev = current;
  return distance;
}

u8* read_data() {
  u8 *line = malloc(1024);
  FILE *file = fopen("data/day_2.dat", "r");
  if(file == NULL) return NULL;
  fgets(line, 1024, file);
  fclose(file);
  return line;
}
