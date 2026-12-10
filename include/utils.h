#include <stdlib.h>
#include <stdio.h>

#define SUCCESS 0
#define FAILURE -1

#define PRINT(...) if (debug) { printf(__VA_ARGS__); }
#define FREE(X) if (X) { free(X); X = NULL; }
#define CLOSE(X) if (X) { fclose(X); X = NULL; }
#define CALLOC(X) calloc(1, X);

#define THROW(...) printf("%s:%d ", __FILE__, __LINE__ ); printf(__VA_ARGS__); printf("\n"); goto cleanup
#define TRY(X) if (SUCCESS != X) { THROW("failed"); } 

int read_file(char* path, char** ret_ptr);
int read_input_no_newline(char* input, int input_size);
int read_input_until_empty_line(char* input, int input_size);

int int_to_string(int x, char** ret_ptr);
