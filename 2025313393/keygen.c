#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

/* Input  */
/* char* seed: seed given as command line argument #1 (argv[1])*/
/* int key: key given as command line argument #2 (argv[2])*/

/* Output  */
/* char* serial: empty array to be filled with generated serial key */
void generate_serial(char *serial, char *seed, int key) {

  /* #################################### */
  /* ######### <Your Code Here> ######### */
  /* #################################### */

  unsigned char no_hypen_serial[20];
  int key_divided16 = key >> 4;  
  int lower4b_key = key & 0xF;      
  int min, max, key_depending;
  for (int i = 0; i < 20; i++) {
  

 
    if (isupper(seed[i])) {
      min = 'A'; 
      max = 'Z'; 
      key_depending = 26;
    }
    else if (isdigit(seed[i])) {
      min = '0'; 
      max = '9'; 
      key_depending = 10;
    }
    else { 
      min = 'a'; 
      max = 'z'; 
      key_depending = 26;
    }


    int temp = (int)seed[i] - ((i < 10 ? key_divided16 : lower4b_key) % key_depending);
    if(temp < min) temp += key_depending;    
    no_hypen_serial[i] = (unsigned char)temp;




  }
  for (int k = 0; k < 5; k++) {
    memcpy(serial + k*5, no_hypen_serial + k*4, 4);
    serial[(k+1)*5 - 1] = '-';
  }
  serial[24] = '\0';
}

int main(int argc, char **argv) {
  char serial[32] = {0};
  char *seed;
  int key;

  if (argc < 3) {
    printf("Seed and Key not provided\n");
    return 1;
  }

  seed = argv[1];
  key = atoi(argv[2]);

  if (strlen(argv[1]) != 20) {
    printf("Incorrect seed format\n");
    return 1;
  }

  if (key < 17 || key > 255) {
    printf("Incorrect key format\n");
    return 1;
  }

  generate_serial(serial, argv[1], atoi(argv[2]));
  printf("%s\n", serial);
  return 0;
}
