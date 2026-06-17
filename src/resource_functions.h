#ifndef RESOURCE_FUNCTIONS_H
#define RESOURCE_FUNCTIONS_H

void FrequencyDisVector (int NumStates, int Lenghtofx, int *x,int *alphabet, double *lambda);

void vector_to_matrix(int * x_vector, int *z_vector, int n, int matrix[n][n]);

void matrix_to_vector(int NumStates,  double matrix[NumStates][NumStates], double vec[NumStates * NumStates]);

void long_vector_to_matrix (const double *P_AB, int NumStates, double  matrix[NumStates][NumStates] );

void alphabet_matrix ( int * alphabet, int NumStates, int matrix[NumStates][NumStates]);

void FrequencyDisMatrix ( int NumStates, int n,  int alphabet_matrix[NumStates][NumStates], int XZ_n_matrix[n][n], double matrix[NumStates][NumStates]);

double Conditional_Prob ( int NumStates, int a, int b,const double * P_AB,const double *P_B);

double conditional_px_given_py( int NumStates, double P_XY[NumStates][NumStates], int x , int y);

void P_YZ ( int NumStates, double (* P_XYZ)[NumStates][NumStates],  double * vector);

void P_XZ ( int NumStates,  double (* P_XYZ)[NumStates][NumStates],  double * vector);

void P_XY ( int NumStates,  double (* P_XYZ)[NumStates][NumStates], double *vector );

void P_X ( int NumStates,  double (* P_XYZ)[NumStates][NumStates], double * PX);

void P_Y ( int NumStates ,  double (* P_XYZ)[NumStates][NumStates], double *PY);

void P_Z ( int NumStates, double (* P_XYZ)[NumStates][NumStates], double *PZ);

void P_XY_matrix ( int NumStates, double P_XYZ[NumStates][NumStates][NumStates], double matrix[NumStates][NumStates]);

void P_YZ_matrix ( int NumStates, double P_XYZ[NumStates][NumStates][NumStates], double matrix[NumStates][NumStates]);

void P_XZ_matrix ( int NumStates, double P_XYZ[NumStates][NumStates][NumStates], double matrix[NumStates][NumStates]);

void ProbabilityXYZ(int n , double P_XYZ[n][n][n] , double (*f)(int, int , int));

void n_bit_prob( int trial, int prob_dim, double *vector,double* prob,double *random);

void sample_3 (int n, int dim , double P_XYZ[dim][dim][dim], double *x_vector,  double *y_vector, double *z_vector, double *v_vector, double * P_X, double *P_Y,double *P_Z);

void print_vec ( int n, double *vector, char * name);

void print_vecI ( int n, int *vector, char * name);

void print_3D_matrix (int n, double matrix[n][n][n]);

void print_2D_matrix(int n, double matrix[n][n]);

void W_dis (int NumStates, const double *lambdaX , double P_XY[NumStates][NumStates], double matrix[NumStates][NumStates]);

void W_disVector (int NumStates,const double *lambdaA,const double *P_AB_vector, const double * P_B_vector, double * vector);

double ad_payoff ( int *x_vector, int *y_vector, int *z_vector, int n, int NumStates, double Q_YZ_Bob[NumStates][NumStates], double Q_XZ_Alice[NumStates][NumStates], int *alphabet, int alphabet_matrix[NumStates][NumStates]);

double ad_payoff_joint ( int *x_vector, int *y_vector, int *z_vector, int n, int NumStates, double Q_YZ_Bob[NumStates][NumStates], double Q_XZ_Alice[NumStates][NumStates], int *alphabet, int alphabet_matrix[NumStates][NumStates]);

double the_value_of_the_game ( int *x_vector, int *y_vector, int *z_vector, int n, int NumStates, double Q_YZ_Bob[NumStates][NumStates], double Q_XZ_Alice[NumStates][NumStates], int *alphabet, int alphabet_matrix[NumStates][NumStates]);

void combined_payoff ( int *x_vector, int *y_vector, int *z_vector, int n, int NumStates, double Q_YZ_Bob[NumStates][NumStates], double Q_XZ_Alice[NumStates][NumStates], int *alphabet, int alphabet_matrix[NumStates][NumStates], double *answer);

//------------------------------------------------
//ENTROPY FUNCTIONS USED ABOVE

double ShannonEntropy ( double *p, int NumStates );

double ShannonEntropy3D ( int NumStates, double p[NumStates][NumStates][NumStates]);

double RelativeEntropy (double *p , double *q, int NumStates);

double RelativeEntropyAlpha( double *p, double *q , double alpha, int NumStates);


double wealthN (double *p , double *q,double *n, int NumStates, double wi);

double WealthRatio (double *Alice, double *Bob, double *TrueDis , int NumStates, int n);

double RationalIndividual (double *TrueDis, double *Bob, int NumStates,  double RiskAdv);

double FracWealthStr (double *lambda, double *Alice, int NumStates, int n);

double OpBet (int letter,  double *TrueProb, double *Bob, int NumStates, double eta);

double Optimal_Bet(int x,double beta, double *P_X, double *Q_B_X, int NumStates);

void Optimal_Bet_vector( double beta, double *P_X, double *Q_B_X, double * vector, int NumStates);

void Odds_vector ( double *P_X, double gamma, double * vector, int NumStates);

void Alice_Bet (double *P_X, double *Q_B, double error, double confidence,int NumStates, double * Alice_bet);

#endif
