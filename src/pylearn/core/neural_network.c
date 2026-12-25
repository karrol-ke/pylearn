#include <stdio.h>
#include <stdlib.h>

// -- FORWARD PROPAGATION --

void forward_propagation(int layer_count, int *neurons, double **weights, double **bias, double **activations){

}

int neural_network(
    // Data parameters
    const double *data,
    const char *target,
    int rows,
    int columns,
    // Network parameter
    int input_layer,
    int middle_layer_count,
    int middle_layer,
    int output_layer

    /*
    -1 = Invalid neural network parameters.
    -2 = Memory allocation failed.
    */
){
    if (data == NULL || target == NULL || rows <= 0 || columns <= 0 || input_layer <= 0 || middle_layer_count < 0 || middle_layer <= 0 || output_layer <= 0 || columns != input_layer){
        return -1;
    }

    // -- NETWORK ARCHITECTURE --

    int layer_count = middle_layer_count + 2;
    int *neurons = malloc(layer_count * sizeof(int));

    if(neurons == NULL){return -2;}

    // Listing neurons
    neurons[0] = input_layer;
    for (int i = 1; i <= middle_layer_count; i++){
        neurons[i] = middle_layer;
    }
    neurons[layer_count - 1] = output_layer;

    // -- MEMORY ALLOCATION --

    double **weights = calloc(layer_count - 1, sizeof(double *));
    double **bias = calloc(layer_count - 1, sizeof(double *));
    double **activations = calloc(layer_count, sizeof(double *));

    if (weights == NULL || bias == NULL || activations == NULL){
        free(weights);
        free(bias);
        free(activations);
        free(neurons);
        return -2;
    }

    // Allocate weights and bias and activations
    for (int i = 0; i < (layer_count - 1); i++){
        weights[i] = malloc(neurons[0] * neurons[i + 1] * sizeof(double));
        bias[i] = calloc(neurons[i + 1], sizeof(double));
    }

    for (int i = 0; i < layer_count; i++){
        activations[i] = calloc(neurons[i], sizeof(double));
    }

    // Initialize weights and bias
    for (int i = 0; i < (layer_count - 1); i++){
        
        int previous = neurons[i];
        int current = neurons[i + 1];

        for (int x = 0; x < current; x++){
            for (int y = 0; y < previous; y++){
                int index = x * previous + y;
                weights[i][index] = ((double)rand() / RAND_MAX - 0.5) * 0.6;
            }

            bias[i][x] = 0.0;
        }
    }
    
}