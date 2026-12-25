#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// -- ACTIVATION FUNCTIONS --

double sigmoid(double x){
    if (x >= 0.0){
        return 1.0 / (1.0 + exp(-x));
    }
    double e = exp(x);
    return e / (1.0 + e);
}

void softmax(double *values, int size){
    double max = values[0];
    double sum = 0.0;

    for (int i = 1; i < size; i++){
        if (values[i] > max)
            max = values[i];
    }

    for (int i = 0; i < size; i++){
        values[i] = exp(values[i] - max);
        sum += values[i];
    }

    for (int i = 0; i < size; i++){
        values[i] /= sum;
    }
}

// -- FORWARD PROPAGATION --

void forward_propagation(int layer_count, int *neurons, double **weights, double **bias, double **activations){

    for (int layer = 0; layer < (layer_count - 1); layer++){
        int previous = neurons[layer];
        int current = neurons[layer - 1];

        for (int i = 0; i < current; i++){
            double z = bias[layer][i];

            for (int x = 0; x < previous; x++){
                int index = i * previous + x;
                z += activations[layer][x] * weights[layer][index];
            }

            // Applaying sigmoid
            if (layer == layer_count - 2){
                activations[layer + 1][i] = z;
            }else{
                activations[layer + 1][i] = sigmoid(z);
            }
        }
        
        // Output layer: Softmax is applied after this loop
        if (layer == layer_count - 2){
            softmax(activations[layer + 1], current);
        }
    }

}

// -- LOSS CALCULATION --

double calculate_loss(const double *target, const double *prediction, int output_size){
    double loss = 0.0;

    for (int i = 0; i < output_size; i++){
        if (target[i] != 0.0){
            double p = prediction[i];

            // Prevent log(0)
            if (p < 1e-15)
                p = 1e-15;

            loss -= target[i] * log(p);
        }
    }

    return loss;
}

// -- BACKPROPAGATION --

void backward_propagation(int layer_count, int *neurons, double **weights, double **activations, double **deltas, const double *target){
    int output_layer = layer_count - 1;

    // 1. Output layer error
    int output_size = neurons[output_layer];

    for (int i = 0; i < output_size; i++){
        deltas[output_layer][i] = activations[output_layer][i] - target[i];
    }

    // 2. Hidden layer errors
    for (int layer = output_layer - 1; layer >= 1; layer--){
        int current = neurons[layer];
        int next = neurons[layer + 1];

        for (int j = 0; j < current; j++){
            double error = 0.0;

            for (int k = 0; k < next; k++){
                int index = k * current + j;
                error += weights[layer][index] * deltas[layer + 1][k];
            }

            double a = activations[layer][j];

            // Sigmoid derivative
            deltas[layer][j] = error * a * (1.0 - a);
        }
    }
}

// -- UPDATE WEIGHTS AND BIASES --

void update_weights(int layer_count, int *neurons, double **weights, double **biases, double **activations, double **deltas, double learning_rate){
    for (int layer = 0; layer < layer_count - 1; layer++){
        int previous = neurons[layer];
        int current = neurons[layer + 1];

        for (int j = 0; j < current; j++){

            for (int k = 0; k < previous; k++){
                int index = j * previous + k;
                double gradient = deltas[layer + 1][j] * activations[layer][k];
                weights[layer][index] -= learning_rate * gradient;
            }

            // Update bias
            biases[layer][j] -= learning_rate * deltas[layer + 1][j];
        }
    }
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