#include <stdio.h>
#include <string.h>
#include <stdint.h>
int8_t output[10] ;
void B2ZS_coding(uint8_t input[], int8_t output[], uint8_t size) {
  int8_t last_polarity = 1; 

  for (uint8_t i = 0; i < size; i++) {
      if (input[i] == 1) {
          last_polarity = -last_polarity;  
          output[i] = last_polarity;
      }
      else if (i < size - 1 && input[i] == 0 && input[i + 1] == 0) {
          last_polarity = -last_polarity;  
          output[i] = last_polarity;
          output[i + 1] = last_polarity; 
          i++;  
      }
      else {
          output[i] = 0;
      }
  }
}

int main(void)
{
    uint8_t input[10] = {1, 0, 1, 1, 0, 0, 0, 0, 1, 1};
    B2ZS_coding(input, output, 10); 
    for (uint8_t i = 0; i < 10; i++) {
        printf("%d ", output[i]);
    }
    return 0;
    
}