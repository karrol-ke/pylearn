#include <stdio.h>
#include <stdlib.h>

int neural_network(
    // Data parameters
    const double *data,
    int rows,
    int columns,
    // Network parameter
    int input_layer,
    int middle_layer_count,
    int middle_layer,
    int output_layer
){
    if (data == NULL || rows <= 0 || columns <= 0 || input_layer <= 0 || middle_layer_count < 0 || middle_layer <= 0 || output_layer <= 0 || columns != input_layer){
        return -1;
    }

    // -- NETWORK ARCHITECTURE --

    int layer_count = middle_layer_count + 2;
    int *neurons = malloc(layer_count * sizeof(int));

    if(neurons == NULL){return -1;}

    // Listing neurons
    neurons[0] = input_layer;
    for (int i = 1; i <= middle_layer_count; i++){
        neurons[i] = middle_layer;
    }
    neurons[layer_count - 1] = output_layer;

    // -- MEMORY ALLOCATION --

    double **weights = calloc(layer_count - 1, sizeof(double *));
    
}