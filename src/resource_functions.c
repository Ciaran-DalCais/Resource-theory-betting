#include "resource_functions.h"
#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#include<time.h>






///--------------------------------------------------------
///-------------------------------------------------------
///FUNCTIONS FROM ENTROPY_FUNCTION.C USED IN FUNCTIONS BELOW
///
///-----------------------------
/// SHANNON ENTROPY
///-----------------------------
///
///

double ShannonEntropy ( double *p, int NumStates )
{
        double entropy = 0.0;
        for (int i =0; i < NumStates; i ++){
                if ( p[i] > 0.0){
                        entropy -= p[i]*log2(p[i]);
                } else {
                        entropy = entropy;
                }
        }
        return entropy;
}

double ShannonEntropy3D ( int NumStates, double p[NumStates][NumStates][NumStates])
{
        double entropy = 0.0;

        for (int i = 0; i < NumStates; i++){
                for (int j =0; j < NumStates; j++){
                        for (int k = 0; k < NumStates; k++){
                                if (p[i][j][k] > 0.0){
                                        entropy -= p[i][j][k] * log2(p[i][j][k]);
                                }
                        }
                }
        }
        return entropy;
}


// ------------------------------
// RELATIVE ENTROPY FUNCTIONS
// ------------------------------
//

double RelativeEntropy (double *p , double *q, int NumStates)
{
        double kl = 0.0;
        for (int i = 0; i < NumStates; i ++){
                if ( p[i] > 1e-15 && q[i] > 1e-15) {
                        kl += p[i] * log2 (p[i] / q[i]);
                }
        }
        return kl;
}
double RelativeEntropyAlpha( double *p, double *q , double alpha, int NumStates)
{
        double kl = 0.0;
        double sum = 0.0;
        double sgn = ( alpha > 0 ) - ( alpha < 0 );

        for ( int i = 0 ; i < NumStates; i ++){
                if ( p[i] > 1e-15 && q[i] > 1e-15){
                        sum += pow(p[i], alpha) * pow( q[i], 1-alpha);
                }
        }
        kl = (sgn / (1-alpha)) * log2 (sum);
        return kl;
}
// -----------------------
// WEALTH GROWTH FUNCTIONS
// -----------------------
//

//Wealth growth after n rounds 

double wealthN (double *p , double *q,double *n, int NumStates, double wi)   //n vector gives the number of times the ith outcome occured

{
        double wf = wi;
        double frac = 0.0;

        for (int i = 0; i < NumStates ; i ++){
                if ( p[i] > 1e-15 && p[i] > 1e-15 ){
                        frac = p[i]/q[i];
                        wf *= pow(frac, n[i]);
                }
        }
        return wf;
}

//Wealth as n goes to infinity

double WealthRatio (double *Alice, double *Bob, double *TrueDis , int NumStates, int n)
{
        double ratio = 0.0;
        double rel1 = RelativeEntropy( TrueDis, Bob, NumStates);
        double rel2 = RelativeEntropy( TrueDis, Alice, NumStates);

        double ex = n * ( rel1 - rel2);

        ratio = pow(2, ex);
        return ratio;

}

//Wealth of a Rational Individual
//

double RationalIndividual (double *TrueDis, double *Bob, int NumStates,  double RiskAdv)
{
        if ( RiskAdv == 1){ 
                RiskAdv = 1 - 1e-15; 
        }else if (RiskAdv > 1 || RiskAdv < 0){
                printf("Invalid risk assesment\n");
                return -1.0;
        }

        double wealth = 0.0;
        double alpha = 1/(1-RiskAdv);

        wealth = alpha * RelativeEntropy( TrueDis, Bob, NumStates) + (1-alpha) * RelativeEntropyAlpha ( TrueDis, Bob, alpha, NumStates);

        return wealth;
}


///
///---------------------------------------------
///OPTIMAL STATEGIES AND GENERATING ODDS VECTORS
///---------------------------------------------
///


//fraction Alice should allocate to each string x^n
//
//
double FracWealthStr (double *lambda, double *Alice, int NumStates, int n)
{
        double DisEntropy = ShannonEntropy (lambda, NumStates);
        double RelEntropy = RelativeEntropy ( lambda, Alice, NumStates);
        double ex = -n*(DisEntropy + RelEntropy);
        double wealth = pow(2.0,ex);

        return wealth;
}

//Alice's Optimal Bet

double OpBet (int letter,  double *TrueProb, double *Bob, int NumStates, double eta)
{
        // eta is given by various constrint ( eq17 of resourse theory of gambling)
        // In the CRRA family of functions, with beta >0 the relative risk adversion parameter
        // eta is equal to 1/(1-beta)
        if (letter < 0 || letter >= NumStates){
                printf("ERROR: letter index out of range\n");
                return -1.0;
        }


        double bet = 0.0;
        double numerator = 0.0;
        double denominator = 0.0;

        for (int i =0; i < NumStates; i++){
                if (TrueProb[i] < 0.0 || Bob[i] < 0.0){
                        printf("ERROR: negative probability encountered\n");
                        return -1;
                } else if (Bob[i] > 0.0 && TrueProb[i] > 0.0){
                        denominator += pow(TrueProb[i],eta)*pow(Bob[i],1-eta);
                }
        }

        numerator = pow(TrueProb[letter],eta) * pow( Bob[letter], 1-eta);

        if (denominator == 0.0){
                printf("ERROR: In OpBet function attempts to divide by 0\n");
                return -1.0;
        }

        bet = numerator / denominator;

        return bet;
}

//Optimal Strategy for a given risk parameter beta, given probablity distribution P_X and a given odds distribution Q_B_X
//

double Optimal_Bet(int x,double beta, double *P_X, double *Q_B_X, int NumStates){

        double Z = 0.0;

        double num = pow(P_X[x], 1/(1-beta)) * pow(Q_B_X[x], (0-beta)/(1-beta));

        for (int i = 0 ; i < NumStates; i++){

                Z +=  pow(P_X[i], 1/(1-beta)) * pow(Q_B_X[i], (0-beta)/(1-beta));
        }

        return num/Z;
}

void Optimal_Bet_vector( double beta, double *P_X, double *Q_B_X, double * vector, int NumStates){
        double Z = 0.0;

        for (int i = 0; i < NumStates; i++){

                Z +=  pow(P_X[i], 1/(1-beta)) * pow(Q_B_X[i], (0-beta)/(1-beta));
        }

        for (int j =0; j < NumStates; j++){

                vector[j] = ( pow(P_X[j], 1/(1-beta)) * pow(Q_B_X[j], (0-beta)/(1-beta))) / Z;
        }

}


//Odds making function with a tolerence gamma and a given probablity distribution P_X
//

void Odds_vector ( double *P_X, double gamma, double * vector, int NumStates){

        double error=0;

        //first we get a rough vector value from the error and P_X

        for (int i = 0 ; i < NumStates; i++){

                vector[i] = 0.0;

                error = gamma * ( -1 + ( 2 * rand() / (double)RAND_MAX));
                vector[i] = fabs(P_X[i] + error);
        }

        //We normalise the vector

        double sum = 0;

        for (int i = 0; i < NumStates; i++){
                sum += vector[i];
        }

        for (int i = 0; i < NumStates; i++){

                vector[i] = vector[i]/sum;

        }
}


//For the purpose of comparing with the optimal stategy we make a function for Alice to assign odds.

void Alice_Bet (double *P_X, double *Q_B, double error, double confidence,int NumStates, double * Alice_bet){

        double sum = 0.0;

        //Alice makes an original bet based on her opinion of the probablity distribution.

        Odds_vector( P_X, error, Alice_bet, NumStates);

        //Alice compares her bet to Bob's and uses it to adjust her bet

        for (int i = 0; i < NumStates; i++){

                Alice_bet[i] = fabs(confidence*Alice_bet[i] + (1-confidence)*Q_B[i]);
                sum += Alice_bet[i];
        }

        //Renormalise Alice's betting vector

        for (int i =0; i < NumStates; i++){

                Alice_bet[i] = Alice_bet[i] / sum;
        }

}




///------------------------------------------------------------
///FREQUENCY DISTRIBUTIONS AND MATRIC TO VECTOR TRANSFORMATIONS
///------------------------------------------------------------
///
///


// We consider a string x^n with a frequency distribution lamda(x^n)
//

void FrequencyDisVector (int NumStates, int Lenghtofx, int *x,int *alphabet, double *lambda)
{

        for (int i = 0; i < NumStates; i++){
                for (int j = 0; j < Lenghtofx ; j++){
                        if ( x[j] == alphabet[i]){
                                lambda[i]++;
                        }
                }
        }
}

//We apply the above function to the string (x^n,z^n)
//
//


void vector_to_matrix(int * x_vector, int *z_vector, int n, int matrix[n][n])
{
        for(int i =0; i < n; i++){
                for (int j =0; j < n; j++){

                        if( x_vector[i] == 0.0 || z_vector[j] == 0.0){

                                matrix[i][j] = 0.0;
                        } else if ( x_vector[i] != 0.0 && z_vector[j] != 0.0){

                                matrix[i][j] = x_vector[i]*(double)n + z_vector[j];
                        }
                }
        }
}


void matrix_to_vector(int NumStates,  double matrix[NumStates][NumStates], double vec[NumStates * NumStates])
{
        /*
        int size = sizeof(vec)/sizeof(double);
        int size2 = sizeof(matrix)/sizeof(double);

        if(size !=  NumStates * NumStates){
                printf("ERROR: vector has only %d entries instead of %d.\n", size, NumStates * NumStates);
        }

        if(size2 !=  NumStates * NumStates){
                printf("ERROR: matrix has only %d entries instead of %d. \n", size2, NumStates * NumStates);
        } */


        for ( int i =0; i < NumStates; i++){
                for (int j=0 ; j < NumStates ; j++){
                        vec[(NumStates * i) + j] = matrix[i][j];
                }
        }
}


void long_vector_to_matrix (const double *P_AB, int NumStates, double  matrix[NumStates][NumStates] ){

        for (int i =0; i < NumStates ; i++){
                for (int j = 0 ; j < NumStates; j++){

                        matrix[i][j] = P_AB[ NumStates*i + j ];
                }
        }
}


void alphabet_matrix ( int * alphabet, int NumStates, int  matrix[NumStates][NumStates])
{

        for (int i =0; i < NumStates; i ++){
                for (int j =0; j < NumStates; j++){
                        matrix[i][j] = alphabet[i]*NumStates + alphabet[j];
                }
        }
}

void FrequencyDisMatrix ( int NumStates, int n,  int alphabet_matrix[NumStates][NumStates], int XZ_n_matrix[n][n], double matrix[NumStates][NumStates]){


        for (int i = 0; i < NumStates ; i ++){
                for ( int j = 0; j < NumStates; j++){
                        for (int t = 0; t < n ; t++){
                                for (int s =0; s < n ; s++){
                                        if ( alphabet_matrix[i][j] == XZ_n_matrix[t][s]){
                                                matrix[i][j]++;
                                        }
                                }
                        }
                }
        }
}


///
///
///-----------------------------------------
///CONDITIONAL PROBABILITY AND DISTRIBUTIONS
///-----------------------------------------
///
///

double Conditional_Prob ( int NumStates, int a, int b,const double * P_AB,const double *P_B){

        return P_AB[NumStates*a + b] / P_B[b];

}

double conditional_px_given_py( int NumStates, double P_XY[NumStates][NumStates], int x , int y)
                                                                                  //
{
        double p_y = 0.0;

        for ( int xi = 0 ; xi < NumStates ; xi++){
                p_y += P_XY[xi][y];
        }

        if (p_y == 0){
                printf("Invalid probability for y. Assigned conditional probability 0 instead to matrix entry\n");
                return 0;
        }

        return P_XY[x][y] / p_y;
}

// CONDITIONAL PROBABILITY
void P_YZ ( int NumStates, double (* P_XYZ)[NumStates][NumStates], double * vector)
{
        //We assume that the tripartite probablity distribution is represented by a vector of lenght NumStates^3
        //


        for (int i =0; i < NumStates; i++){
                for (int j = 0; j < NumStates; j++){
                        for( int k = 0; k < NumStates; k++){

                                vector[NumStates*i + j] += P_XYZ[k][i][j];
                        }
                }
        }
}



void P_XZ ( int NumStates, double (* P_XYZ)[NumStates][NumStates], double * vector)
{
        //Assue a tripartite probablity distribution represented by a vector of lenght NumStates^3

        for (int i = 0; i < NumStates; i++){
                for (int j =0; j < NumStates; j++){
                        for (int k = 0; k < NumStates; k++){

                                vector[NumStates*i + j ] += P_XYZ[i][k][j];
                        }
                }
        }
}


void P_XY ( int NumStates,  double (* P_XYZ)[NumStates][NumStates], double *vector )
{
        //Assue a tripartite probablity distribution represented by a vector of lenght NumStates^3


        for (int i = 0; i < NumStates; i++){
                for (int j =0; j < NumStates; j++){
                        for (int k = 0; k < NumStates; k++){

                                vector[NumStates*i + j ] += P_XYZ[i][j][k];
                        }
                }
        }
}



void P_X ( int NumStates,  double (* P_XYZ)[NumStates][NumStates], double * PX)
{
        //Assue a tripartite probablity distribution represented by a vector of lenght NumStates^3

        for (int i = 0; i < NumStates; i++){
                PX[i] = 0.0;
                for (int j =0; j < NumStates; j++){
                        for (int k = 0; k < NumStates; k++){

                                PX[i] += P_XYZ[i][j][k];
                        }
                }
        }
}



void P_Y ( int NumStates,  double (* P_XYZ)[NumStates][NumStates], double *PY)
{
        //Assue a tripartite probablity distribution represented by a vector of lenght NumStates^3

        for (int i = 0; i < NumStates; i++){
                PY[i] = 0.0;
                for (int j =0; j < NumStates; j++){
                        for (int k = 0; k < NumStates; k++){

                                PY[i] += P_XYZ[j][i][k];
                        }
                }
        }
}



void P_Z (int NumStates,  double (* P_XYZ)[NumStates][NumStates], double *PZ)
{
        //Assue a tripartite probablity distribution represented by a vector of lenght NumStates^3

        for (int i = 0; i < NumStates; i++){
                PZ[i] = 0.0;
                for (int j =0; j < NumStates; j++){
                        for (int k = 0; k < NumStates; k++){

                                PZ[i] += P_XYZ[j][k][i];
                        }
                }
        }
}



void P_XY_matrix ( int NumStates, double P_XYZ[NumStates][NumStates][NumStates], double matrix[NumStates][NumStates])
{
        for (int i=0; i < NumStates; i++){
                for (int j = 0; j < NumStates; j++){
                        matrix[i][j] = 0.0;
                        for (int k = 0; k < NumStates; k++){

                                matrix[i][j] += P_XYZ[i][j][k];
                        }
                }
        }
}

void P_YZ_matrix ( int NumStates, double P_XYZ[NumStates][NumStates][NumStates], double matrix[NumStates][NumStates])
{
        for (int i=0; i < NumStates; i++){
                for (int j = 0; j < NumStates; j++){
                        matrix[i][j] = 0.0;
                        for (int k = 0; k < NumStates; k++){

                                matrix[i][j] += P_XYZ[k][i][j];
                        }
                }
        }
}


void P_XZ_matrix ( int NumStates, double P_XYZ[NumStates][NumStates][NumStates], double matrix[NumStates][NumStates])
{
        for (int i=0; i < NumStates; i++){
                for (int j = 0; j < NumStates; j++){
                        matrix[i][j] = 0.0;
                        for (int k = 0; k < NumStates; k++){

                                matrix[i][j] += P_XYZ[i][k][j];
                        }
                }
        }
}


////////////////////////////////////////////
///
///------------------------------------------
///GENERATING PROBABILITY MATRICES AND VECTORS
///-----------------------------------------
///
/////////////////////////////////////////////


//Generate a tripartite distribution P_XYZ from a function (x,y,z):

void ProbabilityXYZ(int n , double P_XYZ[n][n][n] , double (*f)(int, int , int))
{
        double sum = 0.0;

        for (int i =0; i < n; i++){
                for (int j =0; j < n; j++){
                        for (int k =0 ; k < n; k++){

                                P_XYZ[i][j][k] = f(i,j,k);
                                sum += P_XYZ[i][j][k];
                        }
                }
        }

        for (int i =0; i < n ; i++){
                for (int j =0; j < n ; j++){
                        for (int k =0; k < n; k++){

                                P_XYZ[i][j][k] = P_XYZ[i][j][k] / sum;
                                }
                }
        }
}


//Generate a tripartite probabiliy distribution based on 3 vectors:

void ProbabiliyXYZ_vector(int NumStates, double * x_vector, double * y_vector, double * z_vector, double P_XYZ[NumStates][NumStates][NumStates]){

	for(int i = 0; i < NumStates; i++){
		for(int j = 0; j < NumStates; j++){
			for(int k =0; k < NumStates; k++){

				P_XYZ[i][j][k] = x_vector[i]*y_vector[j]*z_vector[k];
			}
		}
	}

	//make sure the matrix is normalised. 
	
	double sum = 0.0;
	
        for (int i =0; i < NumStates ; i++){
                for (int j =0; j < NumStates ; j++){
                        for (int k =0; k < NumStates; k++){

                                P_XYZ[i][j][k] = P_XYZ[i][j][k] / sum;
                                }
                }
        }
}




void n_bit_prob( int trial, int prob_dim, double *vector,double* prob,double *random){
        /*

        double ss = sizeof(prob)/sizeof(double);
        int s = s;

        if ( s /= n){
                printf("ERROR: dimension mismatch in n_bit_prob. %d bits and %d dim \n", n , s);
        }
        */



        for (int i =0; i < trial; i++){
               double ph = 0.0;
               //double pl = 0.0;
               vector[i] = 0.0;
               for (int j =0; j < prob_dim; j++){
                       ph += prob[j];
                       //pl = ph - prob[j];

                       if ( ph <  random[i]  ){
                               vector[i]++;
                       }
               }
        }
}


void sample_3 (int n, int dim , double P_XYZ[dim][dim][dim], double *x_vector,  double *y_vector, double *z_vector, double *v_vector, double * P_X, double *P_Y,double *P_Z)
{
        //Here we assume an alphabet of {000, ..., 111} = {0, ..., 7}. (i.e 3-bit)

        //initalise dummy vectors

        //double P_X[dim] ;
        //double P_Y[dim] ;
        //double P_Z[dim] ;

        //calculate P_X, P_Y, P_Z from the original probability distribution

        for (int i =0; i < dim; i++){
                P_X[i] = 0.0;
                P_Y[i] = 0.0;
                P_Z[i] = 0.0;
                for (int j = 0; j < dim; j++){
                        for (int k =0; k < dim; k++){

                                P_X[i] += P_XYZ[i][j][k];
                                P_Y[i] += P_XYZ[j][i][k];
                                P_Z[i] += P_XYZ[j][k][i];
                        }
                }
        }

        double v = 0.0;



        for (int i =0; i < n; i++){

                srand((i+1)*time(NULL));

                v = (double) rand() / ((double) RAND_MAX + 1.0);

                v_vector[i] = v;
        }

        n_bit_prob(n, dim, x_vector, P_X, v_vector);
        n_bit_prob(n, dim, y_vector, P_Y, v_vector);
        n_bit_prob(n, dim, z_vector, P_Z, v_vector);
}

////////////////////////////////////////////////
///
///VECTOR AND MATRIX PRINTING FUNCTIONS
///
/////////////////////////////////////////////////

void print_vec ( int n, double *vector, char * name){
        printf (" %s is : [", name);
        for ( int i =0; i < n; i++){
                printf( "  %lf   ", vector[i]);
        }
        printf(" ] \n");
}

void print_vecI ( int n, int *vector, char * name){
        printf (" %s is : [", name);
        for ( int i =0; i < n; i++){
                printf( "  %d   ", vector[i]);
        }
        printf(" ] \n");
}


void print_3D_matrix (int n, double matrix[n][n][n]){

        double sum = 0.0;

        printf("The value of the probability matrix is : \n");

        for (int i =0; i < n ; i++){
                printf("\n");
                printf("\n");

                for( int j =0; j < n; j++){

                        printf("[");

                        for (int k =0; k < n ; k++){

                                printf("  %lf  ", matrix[i][j][k]);
                                sum += matrix[i][j][k];
                        }
                        printf("]\n");
                }
        }
        printf("\n");

        printf("The sum of all the entries in the matrix is: %lf \n", sum);
}

void print_2D_matrix(int n, double matrix[n][n]){

        for (int i =0; i< n; i++){
                printf("[");
                for(int j =0; j< n; j++){

                        printf("  %lf  ", matrix[i][j]);
                }

                printf("]\n");
        }

}




///
///
///----------------------------------------------------------
///PAYOFF FUNCTIONS
///----------------------------------------------------------
///
///

///The distribution W_XZ(x,z) = lambda_x^n(x)P_XZ(z|x)

void W_dis (int NumStates, const double *lambdaX , double P_XY[NumStates][NumStates], double matrix[NumStates][NumStates]) // matrix[NumStates][NumStates]

{

        for (int i = 0; i < NumStates; i++){
                for (int j =0; j < NumStates; j++){

                        matrix[i][j] = lambdaX[i] * conditional_px_given_py( NumStates, P_XY, j, i);
                }
        }
}

void W_disVector (int NumStates,const double *lambdaA,const double *P_AB_vector, const double * P_B_vector, double * vector){     //double vector[NumStates*NumStates]

        for ( int i =0 ; i < NumStates; i++){
                for (int j =0; j < NumStates; j++){

                        vector[NumStates*i + j] = lambdaA[i] * Conditional_Prob( NumStates, i, j, P_AB_vector, P_B_vector);
                }
        }
}



double ad_payoff ( int *x_vector, int *y_vector, int *z_vector, int n, int NumStates, double Q_YZ_Bob[NumStates][NumStates], double Q_XZ_Alice[NumStates][NumStates], int *alphabet, int alphabet_matrix[NumStates][NumStates])

{
        //prevent corruption of NumStates

        int n1 = NumStates;
        int n2 = n;

        //printf("The value of n1 is %d and n2 is %d \n", n1, n2);
        //printf("The value of NumStates is %d and dim n is %d \n", NumStates, n);

        //Initalise vectors and matrices
        int (*xz_matrix)[n] = malloc(n * sizeof(*xz_matrix));
        int (*yz_matrix)[n] = malloc(n * sizeof(*yz_matrix));

        if (n2 != n){
                printf("The value of n was corrupted after setting the xz_matrix and the yz_matrix: n = %d",	n);
                return 0.0;
        }


        double (*xz_frequency)[NumStates] = malloc( NumStates * sizeof(*xz_frequency));
        double (*yz_frequency)[NumStates] = malloc(NumStates * sizeof(*yz_frequency));
        double (*x_frequency) = malloc(NumStates * sizeof(double));
        double *y_frequency = malloc(NumStates * sizeof(double));
        double *xz_frequency_vector = malloc(NumStates * NumStates * sizeof(double));
        double *yz_frequency_vector = malloc(NumStates * NumStates * sizeof(double));
        double (*W_XZ)[NumStates] = malloc(NumStates* sizeof(*W_XZ));
        double (*W_YZ)[NumStates] = malloc(NumStates * sizeof(*W_YZ));
        double *W_XZ_vector = malloc(NumStates*NumStates * sizeof(double));
        double *W_YZ_vector = malloc(NumStates * NumStates * sizeof(double));

        if (xz_frequency == NULL){
                printf("xz_frequency failed to allocate memory");
                return -1.0;
        }

        if (yz_frequency == NULL){
                printf("yz_frequency failed to allocate memory");
                return -1.0;
        }

        if (x_frequency == NULL){
                printf("x_frequency failed to allocate memory");
                return -1.0;
        }
        if (y_frequency == NULL){
                printf("y_frequency failed to allocate memory");
                return -1.0;
        }
        if (xz_frequency_vector == NULL){
                printf("xz_frequency_vector failed to allocate memory");
                return -1.0;
        }
        if (yz_frequency_vector == NULL){
                printf("yz_frequency_vector failed to allocate memory");
                return -1.0;
        }
        if (W_XZ == NULL){
                printf("W_XZ failed to allocate memory");
                return -1.0;
        }
        if (W_YZ == NULL){
                printf("W_YZ failed to allocate memory");
                return -1.0;
        }
        if (W_XZ_vector == NULL){
                printf("W_XZ_vector failed to allocate memory");
                return -1.0;
        }
        if (W_YZ_vector == NULL){
                printf("W_YZ_vector failed to allocate memory");
                return -1.0;
        }
        // First we need to create the frequency distribution matrices and the W distribution matrices.

        //printf("NumStates = %d prior to any functions. The value of n (number of rounds) is %d \n", NumStates, n);

        vector_to_matrix( x_vector, z_vector, n, xz_matrix);
        //printf("NumStates = %d after first matrix to vector function \n", NumStates);
        vector_to_matrix( y_vector, z_vector, n, yz_matrix);

        if (n1 !=NumStates){
                printf("NumStates is corrupted after vector_to_matrix function; NumStates = %d, n1 = %d. n = %d \n", NumStates, n1, n);
                return 0.0;
        }

        FrequencyDisMatrix (NumStates, n , alphabet_matrix, xz_matrix, xz_frequency);
        FrequencyDisMatrix (NumStates, n ,alphabet_matrix, yz_matrix, yz_frequency);
        if (n1 !=NumStates){
                printf("NumStates is corrupted after FrequencyDisMatrix function\n");
                return 0.0;
        }

        FrequencyDisVector (NumStates, n , x_vector, alphabet, x_frequency);
        FrequencyDisVector (NumStates, n , y_vector, alphabet, y_frequency);

        if (n1 !=NumStates){
                printf("NumStates is corrupted after FrequencyDisVector function \n");
                return 0.0;
        }
        W_dis (NumStates, x_frequency,Q_XZ_Alice, W_XZ);
        W_dis (NumStates, y_frequency, Q_YZ_Bob, W_YZ);

        if (n1 !=NumStates){
                printf("NumStates is corrupted after W_dis function\n");
                return 0.0;
        }
        //Conversion into vectors

        matrix_to_vector(NumStates, xz_frequency, xz_frequency_vector);
        matrix_to_vector(NumStates, yz_frequency, yz_frequency_vector);

        if (n1 !=NumStates){
                printf("NumStates is corrupted after matrix_to_vector function\n");
                return 0.0;
        }

        matrix_to_vector(NumStates, W_XZ,  W_XZ_vector);
        matrix_to_vector(NumStates, W_YZ, W_YZ_vector);

        if (n1 !=NumStates){
                printf("NumStates is corrupted after matrix_vector function\n");
                return 0.0;
        }
        //Calculating Renyi divergence and Shannon Entropy

        double D_XZ = RelativeEntropy( xz_frequency_vector, W_XZ_vector, NumStates*NumStates);
        double D_YZ = RelativeEntropy( yz_frequency_vector, W_YZ_vector, NumStates*NumStates);

        if (n1 !=NumStates){
                printf("NumStates is corrupted after RelativeEntropy function\n");
                return 0.0;
        }

        double H_ZX = ShannonEntropy( xz_frequency_vector, NumStates * NumStates) - ShannonEntropy( x_frequency, NumStates);
        double H_ZY = ShannonEntropy( yz_frequency_vector, NumStates * NumStates) - ShannonEntropy( y_frequency, NumStates);

        if (n1 !=NumStates){
                printf("NumStates is corrupted after ShannonEntropy function\n");
                return 0.0;
        }
        //Calculating Alice's Payoff
        //
        double ex = n*(D_YZ - D_XZ + H_ZY - H_ZX);
        double payoff = pow(2,ex);


        free(xz_matrix);
        free(yz_matrix);
        free(xz_frequency);
        free(yz_frequency);
        free(x_frequency);
        free(y_frequency);
        free(xz_frequency_vector);
        free(yz_frequency_vector);
        free(W_XZ);
        free(W_YZ);
        free(W_XZ_vector);
        free(W_YZ_vector);

        return payoff;
}


// We consider the case where Alice chooses a conditonal strategy Q^A(z|x) where the product matchs the joint type. Note that both Alice and Bobs strategys are not calculated here
// Instead this code assumes that we have already found such a Q_XZ_A and Q_YZ_B.
// It would be good to write a program that computes such strategys
double ad_payoff_joint ( int *x_vector, int *y_vector, int *z_vector, int n, int NumStates, double Q_YZ_Bob[NumStates][NumStates], double Q_XZ_Alice[NumStates][NumStates], int *alphabet, int alphabet_matrix[NumStates][NumStates])
{

        //Initalise vectors and matrices
        int (*xz_matrix)[n] = malloc(n * sizeof(*xz_matrix));
        int (*yz_matrix)[n] = malloc(n * sizeof(*yz_matrix));
        double (*xz_frequency)[NumStates] = malloc( NumStates * sizeof(*xz_frequency));
        double (*yz_frequency)[NumStates] = malloc(NumStates * sizeof(*yz_frequency));
        double (*x_frequency) = malloc(NumStates * sizeof(double));
        double *y_frequency = malloc(NumStates * sizeof(double));
        double *xz_frequency_vector = malloc(NumStates * NumStates * sizeof(double));
        double *yz_frequency_vector = malloc(NumStates * NumStates * sizeof(double));
        double (*W_XZ)[NumStates] = malloc(NumStates* sizeof(*W_XZ));
        double (*W_YZ)[NumStates] = malloc(NumStates * sizeof(*W_YZ));
        double *W_XZ_vector = malloc(NumStates*NumStates * sizeof(double));
        double *W_YZ_vector = malloc(NumStates * NumStates * sizeof(double));

        if (xz_frequency == NULL){
                printf("xz_frequency failed to allocate memory");
                return -1.0;
        }

        if (yz_frequency == NULL){
                printf("yz_frequency failed to allocate memory");
                return -1.0;
        }

        if (x_frequency == NULL){
                printf("x_frequency failed to allocate memory");
                return -1.0;
        }
        if (y_frequency == NULL){
                printf("y_frequency failed to allocate memory");
                return -1.0;
        }
        if (xz_frequency_vector == NULL){
                printf("xz_frequency_vector failed to allocate memory");
                return -1.0;
        }
        if (yz_frequency_vector == NULL){
                printf("yz_frequency_vector failed to allocate memory");
                return -1.0;
        }
        if (W_XZ == NULL){
                printf("W_XZ failed to allocate memory");
                return -1.0;
        }
        if (W_YZ == NULL){
                printf("W_YZ failed to allocate memory");
                return -1.0;
        }
        if (W_XZ_vector == NULL){
                printf("W_XZ_vector failed to allocate memory");
                return -1.0;
        }
        if (W_YZ_vector == NULL){
                printf("W_YZ_vector failed to allocate memory");
                return -1.0;
        }

        //Caluclate Q^A(x|z) and Q^B(y|z)

        //Create the frequency distribution matrices and the W distribution matrices.

        vector_to_matrix( x_vector, z_vector, n, xz_matrix);
        vector_to_matrix( y_vector, z_vector, n, yz_matrix);

        FrequencyDisMatrix (NumStates, n, alphabet_matrix, xz_matrix, xz_frequency);
        FrequencyDisMatrix (NumStates, n, alphabet_matrix, yz_matrix, yz_frequency);

        FrequencyDisVector (NumStates, n, x_vector, alphabet,  x_frequency);
        FrequencyDisVector (NumStates, n, y_vector, alphabet, y_frequency);

        W_dis (NumStates, x_frequency,Q_XZ_Alice, W_XZ);
        W_dis (NumStates, y_frequency, Q_YZ_Bob, W_YZ);

        //Conversion into vectors

        matrix_to_vector( NumStates, xz_frequency, xz_frequency_vector);
        matrix_to_vector( NumStates, yz_frequency, yz_frequency_vector);

        matrix_to_vector(NumStates, W_XZ,  W_XZ_vector);
        matrix_to_vector(NumStates, W_YZ, W_YZ_vector);

        //Calculating Renyi divergence

        double D_XZ = RelativeEntropy( xz_frequency_vector, W_XZ_vector, NumStates*NumStates);
        double D_YZ = RelativeEntropy( yz_frequency_vector, W_YZ_vector, NumStates*NumStates);

        //Calculating Alice's Payoff
        //
        double ex = n*(D_YZ - D_XZ);
        double payoff = pow(2,ex);


        free(xz_matrix);
        free(yz_matrix);
        free(xz_frequency);
        free(yz_frequency);
        free(x_frequency);
        free(y_frequency);
        free(xz_frequency_vector);
        free(yz_frequency_vector);
        free(W_XZ);
        free(W_YZ);
        free(W_XZ_vector);
        free(W_YZ_vector);



        return payoff;
}





// Alice and Bob's optimal strategies set Q^A(z|x) = P_Z|X (z|x) and Q^B(z|x) = P_Z|Y (z|y). Assuming this is the case we can then calculate the value of the game
//
// NEED TO PUT COMPUTATION OF ALICE'S AND BOB'S OPTIMAL STRATEGIES INTO THIS CODE!!!!!
double the_value_of_the_game ( int *x_vector, int *y_vector, int *z_vector, int n, int NumStates, double Q_YZ_Bob[NumStates][NumStates], double Q_XZ_Alice[NumStates][NumStates], int *alphabet, int alphabet_matrix[NumStates][NumStates])
{
        //Initalise vectors and matrices
        int (*xz_matrix)[n] = malloc(n * sizeof(*xz_matrix));
        int (*yz_matrix)[n] = malloc(n * sizeof(*yz_matrix));
        double (*xz_frequency)[NumStates] = malloc( NumStates * sizeof(*xz_frequency));
        double (*yz_frequency)[NumStates] = malloc(NumStates * sizeof(*yz_frequency));
        double (*x_frequency) = malloc(NumStates * sizeof(double));
        double *y_frequency = malloc(NumStates * sizeof(double));
        double *xz_frequency_vector = malloc(NumStates * NumStates * sizeof(double));
        double *yz_frequency_vector = malloc(NumStates * NumStates * sizeof(double));
        if (xz_frequency == NULL){
                printf("xz_frequency failed to allocate memory");
                return -1.0;
        }

        if (yz_frequency == NULL){
                printf("yz_frequency failed to allocate memory");
                return -1.0;
        }

        if (x_frequency == NULL){
                printf("x_frequency failed to allocate memory");
                return -1.0;
        }
        if (y_frequency == NULL){
                printf("y_frequency failed to allocate memory");
                return -1.0;
        }
        if (xz_frequency_vector == NULL){
                printf("xz_frequency_vector failed to allocate memory");
                return -1.0;
        }
        if (yz_frequency_vector == NULL){
                printf("yz_frequency_vector failed to allocate memory");
                return -1.0;
        }
        

        //First we calculate Alice and Bob's optimal strategies (P_XYZ => Q^A(z|x) => x_vector)


        //We create the frequency distribution matrices and the W distribution matrices.

        vector_to_matrix( x_vector, z_vector, n, xz_matrix);
        vector_to_matrix( y_vector, z_vector, n, yz_matrix);

        FrequencyDisMatrix (NumStates, n, alphabet_matrix, xz_matrix, xz_frequency);
        FrequencyDisMatrix (NumStates, n, alphabet_matrix, yz_matrix, yz_frequency);

        FrequencyDisVector (NumStates, n, x_vector, alphabet,  x_frequency);
        FrequencyDisVector (NumStates, n, y_vector, alphabet, y_frequency);

        //Conversion into vectors

        matrix_to_vector(NumStates, xz_frequency,  xz_frequency_vector);
        matrix_to_vector(NumStates, yz_frequency, yz_frequency_vector);

        //Calculating Shannon entropy

        double H_ZX = ShannonEntropy( xz_frequency_vector, NumStates * NumStates) - ShannonEntropy( x_frequency, NumStates);
        double H_ZY = ShannonEntropy( yz_frequency_vector, NumStates * NumStates) - ShannonEntropy( y_frequency, NumStates);




        //Calculating Alice's Payoff
        //
        double ex = n*(H_ZY - H_ZX);
        double payoff = pow(2,ex);

        free(xz_matrix);
        free(yz_matrix);
        free(xz_frequency);
        free(yz_frequency);
        free(x_frequency);
        free(y_frequency);
        free(xz_frequency_vector);
        free(yz_frequency_vector);

        return payoff;
}


void combined_payoff ( int *x_vector, int *y_vector, int *z_vector, int n, int NumStates, double Q_YZ_Bob[NumStates][NumStates], double Q_XZ_Alice[NumStates][NumStates], int *alphabet, int alphabet_matrix[NumStates][NumStates],double *answer)

{
        //prevent corruption of NumStates

        int n1 = NumStates;
        int n2 = n;

        //printf("The value of n1 is %d and n2 is %d \n", n1, n2);
        //printf("The value of NumStates is %d and dim n is %d \n", NumStates, n);

        //Initalise vectors and matrices
        int (*xz_matrix)[n] = malloc(n * sizeof(*xz_matrix));
        int (*yz_matrix)[n] = malloc(n * sizeof(*yz_matrix));

        if (n2 != n){
                printf("The value of n was corrupted after setting the xz_matrix and the yz_matrix: n = %d",	n);
                exit(1);
        }


        double (*xz_frequency)[NumStates] = malloc( NumStates * sizeof(*xz_frequency));
        double (*yz_frequency)[NumStates] = malloc(NumStates * sizeof(*yz_frequency));
        double (*x_frequency) = malloc(NumStates * sizeof(double));
        double *y_frequency = malloc(NumStates * sizeof(double));
        double *xz_frequency_vector = malloc(NumStates * NumStates * sizeof(double));
        double *yz_frequency_vector = malloc(NumStates * NumStates * sizeof(double));
        double (*W_XZ)[NumStates] = malloc(NumStates* sizeof(*W_XZ));
        double (*W_YZ)[NumStates] = malloc(NumStates * sizeof(*W_YZ));
        double *W_XZ_vector = malloc(NumStates*NumStates * sizeof(double));
        double *W_YZ_vector = malloc(NumStates * NumStates * sizeof(double));

        if (xz_frequency == NULL){
                printf("xz_frequency failed to allocate memory");
                exit(1);
        }

        if (yz_frequency == NULL){
                printf("yz_frequency failed to allocate memory");
                exit(1);
        }

        if (x_frequency == NULL){
                printf("x_frequency failed to allocate memory");
                exit(1);
        }
        if (y_frequency == NULL){
                printf("y_frequency failed to allocate memory");
                exit(1);
        }
        if (xz_frequency_vector == NULL){
                printf("xz_frequency_vector failed to allocate memory");
                exit(1);
        }
        if (yz_frequency_vector == NULL){
                printf("yz_frequency_vector failed to allocate memory");
                exit(1);
        }
        if (W_XZ == NULL){
                printf("W_XZ failed to allocate memory");
                exit(1);
        }
        if (W_YZ == NULL){
                printf("W_YZ failed to allocate memory");
                exit(1);
        }
        if (W_XZ_vector == NULL){
                printf("W_XZ_vector failed to allocate memory");
                exit(1);
        }
        if (W_YZ_vector == NULL){
                printf("W_YZ_vector failed to allocate memory");
                exit(1);
        }
        // First we need to create the frequency distribution matrices and the W distribution matrices.

        //printf("NumStates = %d prior to any functions. The value of n (number of rounds) is %d \n", NumStates, n);

        vector_to_matrix( x_vector, z_vector, n, xz_matrix);
        //printf("NumStates = %d after first matrix to vector function \n", NumStates);
        vector_to_matrix( y_vector, z_vector, n, yz_matrix);

        if (n1 !=NumStates){
                printf("NumStates is corrupted after vector_to_matrix function; NumStates = %d, n1 = %d. n = %d \n", NumStates, n1, n);
                exit(1);
        }

        FrequencyDisMatrix (NumStates, n , alphabet_matrix, xz_matrix, xz_frequency);
        FrequencyDisMatrix (NumStates, n ,alphabet_matrix, yz_matrix, yz_frequency);
        if (n1 !=NumStates){
                printf("NumStates is corrupted after FrequencyDisMatrix function\n");
                exit(1);
        }

        FrequencyDisVector (NumStates, n , x_vector, alphabet, x_frequency);
        FrequencyDisVector (NumStates, n , y_vector, alphabet, y_frequency);

        if (n1 !=NumStates){
                printf("NumStates is corrupted after FrequencyDisVector function \n");
                exit(1);
        }
        W_dis (NumStates, x_frequency,Q_XZ_Alice, W_XZ);
        W_dis (NumStates, y_frequency, Q_YZ_Bob, W_YZ);

        if (n1 !=NumStates){
                printf("NumStates is corrupted after W_dis function\n");
                exit(1);
        }
        //Conversion into vectors

        matrix_to_vector(NumStates, xz_frequency, xz_frequency_vector);
        matrix_to_vector(NumStates, yz_frequency, yz_frequency_vector);

        if (n1 !=NumStates){
                printf("NumStates is corrupted after matrix_to_vector function\n");
                exit(1);
        }

        matrix_to_vector(NumStates, W_XZ,  W_XZ_vector);
        matrix_to_vector(NumStates, W_YZ, W_YZ_vector);

        if (n1 !=NumStates){
                printf("NumStates is corrupted after matrix_vector function\n");
                exit(1);
        }
        //Calculating Renyi divergence and Shannon Entropy

        double D_XZ = RelativeEntropy( xz_frequency_vector, W_XZ_vector, NumStates*NumStates);
        double D_YZ = RelativeEntropy( yz_frequency_vector, W_YZ_vector, NumStates*NumStates);

        if (n1 !=NumStates){
                printf("NumStates is corrupted after RelativeEntropy function\n");
                exit(1);
        }

        double H_ZX = ShannonEntropy( xz_frequency_vector, NumStates * NumStates) - ShannonEntropy( x_frequency, NumStates);
        double H_ZY = ShannonEntropy( yz_frequency_vector, NumStates * NumStates) - ShannonEntropy( y_frequency, NumStates);

        if (n1 !=NumStates){
                printf("NumStates is corrupted after ShannonEntropy function\n");
                exit(1);
        }
        //Calculating Alice's Payoff
        //
        double ex = n*(D_YZ - D_XZ + H_ZY - H_ZX);
        double payoff = pow(2,ex);

	double exj =n*(D_YZ - D_XZ);
	double joint_payoff = pow(2,exj);

	double exg = n*(H_ZY - H_ZX);
	double value_of_game = pow(2, exg);

	double diff = payoff - joint_payoff*value_of_game;

	answer[0] = payoff;
	answer[1] =  joint_payoff;
	answer[2] = value_of_game;
	answer[3] =  diff;


        free(xz_matrix);
        free(yz_matrix);
        free(xz_frequency);
        free(yz_frequency);
        free(x_frequency);
        free(y_frequency);
        free(xz_frequency_vector);
        free(yz_frequency_vector);
        free(W_XZ);
        free(W_YZ);
        free(W_XZ_vector);
        free(W_YZ_vector);

}

