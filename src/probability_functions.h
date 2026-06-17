#ifndef PROBABILIBY_FUNCTIONS_H
#define PROBABILIBY_FUNCTIONS_H

int Z_M(int NumStates);

int Y_M(int NumStates, int z, double percentage);

int X_M(int NumStates, int y, double percentage);

double markov(int NumStates, int i, int j, int k, double percentage);

void markov_state_vectors_3(int len, int NumStates, int *x_vector,int *y_vector,int *z_vector, double percentagezy,double percentageyx);

void markov_state_vectors_common(int len, int NumStates, double *x_vector, double *y_vector,double *z_vector, double percentagezy, double percentagezx);

void markov_distribution(int NumTrials,int NumStates, double P_XYZ[NumStates][NumStates][NumStates], double percentagezy, double percentagexy);

int XOR(int x, int y);

void XOR_state_vectors(int len, int NumStates,int *x_vector, int *y_vector,int *z_vector);

void XOR_distribution(int NumTrials, int NumStates, double P_XYZ[NumStates][NumStates][NumStates]);

double independent(int x, int y, int z);

double xor_func(int x, int y, int z);

double and_func(int x, int y, int z) ;

void Independent_state_vectors(int len, int NumStates,int *x_vector, int *y_vector,int *z_vector);

void AND_state_vectors(int len, int NumStates, int *x_vector, int *y_vector,int *z_vector);

double common_cause(int x, int y, int z);

void gaussian(int NumStates, int NumTrials, double p[NumStates]);

void independent_distribution(int NumStates, int NumTrials, double P_XYZ[NumStates][NumStates][NumStates]);

void AND_distribution(int NumTrials, int NumStates, double P_XYZ[NumStates][NumStates][NumStates]);

#endif
