#include<stdio.h>

void neural_network(
    // Data parameters
    const double *data,
    int row,
    int column,
    // Network parameter
    int input_layer,
    int middle_layer_count,
    int middle_layer,
    int output_layer
){
    // Initiate weight
    double weights[(input_layer * middle_layer) + (middle_layer * middle_layer_count) + (middle_layer * output_layer)];
}