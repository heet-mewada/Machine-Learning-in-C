#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

float training_set[][2] = {
    {0, 0}, {1, 2}, {2, 4}, {3, 6}, {4, 8},
};

#define training_count sizeof(training_set) / sizeof(training_set[0])

float rand_float(void) { return (float)rand() / (float)RAND_MAX; }

float cost_function(float random) {
  float result = 0.0f;
  for (size_t i = 0; i <= training_count; i++) {
    float data_point = training_set[i][1];
    float model_output = data_point * random;
    float distance = model_output - training_set[i][1];
    result += distance * distance;
  }
  result /= training_count;
  return result;
}

int main() {
  srand(time(0));
  float random = rand_float() * 10.0f;

  float epilson = 1e-3;
  float rate = 1e-3;
  for (size_t i = 0; i <= 600; i++) {
    float distance_cost =
        (cost_function(random + epilson) - cost_function(random) / 2);
    random -= distance_cost * rate;
    printf("Cost of training after wiggling %ld times: %f\n", i,
           cost_function(random));
  }
  printf("Value: %f\n", random);
  return 0;
}
