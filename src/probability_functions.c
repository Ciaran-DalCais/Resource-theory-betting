#include "probability_functions.h"
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<math.h>



/////////////////////
///
///MARKOV CHAIN Z -> Y -> X
///
//////////////////////


int Z_M(int NumStates){
    return rand() % NumStates;
}

int Y_M(int NumStates, int z, double percentage) {

    if( percentage > 100 || percentage <= 0.0){
	    printf("percentage is not within bounds");
	    return 0;
    }


    if ((rand() % 100) < percentage){
        return z;       // percentage% copy
    } else{
        int y =  (1 - z) %  NumStates;
        return  y;
    }
}

int X_M(int NumStates, int  y, double percentage) {
    
    if( percentage > 100 || percentage <= 0.0){
	    printf("percentage is not within bounds");
	    return 0;
    }

    if ((rand() % 100) < percentage){
        return y;
    }
    else{
        int x =  (1 - y) % NumStates;
        return  x; 
    }
}

double markov(int NumStates, int i, int j, int k, double percentage){
	double z = Z_M(NumStates);
	double y = Y_M(NumStates, z, percentage);
	double x = X_M(NumStates,y, percentage);

	return z*y*x;
}
void markov_state_vectors_3(int len, int NumStates, int *x_vector,int *y_vector,int *z_vector, double percentagezy,double percentageyx){

	for(int i =0; i < len ; i++){
                
		z_vector[i] = Z_M(NumStates);
		y_vector[i] = Y_M(NumStates, z_vector[i], percentagezy);
		x_vector[i] = X_M(NumStates, y_vector[i], percentageyx);
	}
}

void markov_state_vectors_common(int len, int NumStates, double *x_vector, double *y_vector,double *z_vector, double percentagezy, double percentagezx){

	for(int i =0; i < len ; i++){
		z_vector[i] = Z_M(NumStates);
		y_vector[i] = Y_M(NumStates,z_vector[i], percentagezy);
		x_vector[i] = Y_M(NumStates,z_vector[i], percentagezx);
	
	}
}

void markov_distribution(int NumTrials,int NumStates, double P_XYZ[NumStates][NumStates][NumStates], double percentagezy, double percentagexy){

	for(int i = 0; i< NumStates; i++){
		for(int j = 0; j < NumStates; j++){
			for(int k = 0; k < NumStates; k++){
				P_XYZ[i][j][k] = 0.0;
			}
		}
	}

	for (int t = 0; t < NumTrials; t++){
		int z = abs(Z_M(NumStates) % NumStates);
		int y = abs(Y_M(NumStates,z,percentagezy) % NumStates);
		int x = abs(X_M(NumStates,y,percentagexy) % NumStates);

		if (0<= x && x < NumStates && 0 <= y && y < NumStates && 0 <= z && z < NumStates){
			P_XYZ[x][y][z]++;
		} else if(x < 0 || x >= NumStates ||  y < 0 || y >= NumStates || z < 0 || z >= NumStates){
			printf("State out of bound. x = %d , y = %d, z = %d , Numstates = %d \n", x, y,z, NumStates);

			exit(1);
		}
	}


	for(int i = 0; i< NumStates; i++){
		for(int j = 0; j < NumStates; j++){
			for(int k = 0; k < NumStates; k++){
				P_XYZ[i][j][k] = P_XYZ[i][j][k] /(double) NumTrials;
			}
		}
	}
}

	


///XOR CASE
///
////////////////////////////////

int  XOR(int x, int y) {
    return (x ^ y);
}

void XOR_state_vectors(int len, int NumStates,int *x_vector, int *y_vector,int *z_vector){

        for(int i =0; i < len ; i++){
                x_vector[i] = abs(Z_M(NumStates));
		y_vector[i] = abs(Z_M(NumStates));
		z_vector[i] = abs(XOR( x_vector[i], y_vector[i]));
        }
		
}

void XOR_distribution(int NumTrials,
                      int NumStates,
                      double P_XYZ[NumStates][NumStates][NumStates])
{
    for (int i = 0; i < NumStates; i++) {
        for (int j = 0; j < NumStates; j++) {
            for (int k = 0; k < NumStates; k++) {
                P_XYZ[i][j][k] = 0.0;
            }
        }
    }

    for (int t = 0; t < NumTrials; t++) {

        int z = abs(Z_M(NumStates) % NumStates);
        int y = abs(Z_M(NumStates) % NumStates);
        int x = abs(XOR(z, y) % NumStates);

        if (x >= 0 && x < NumStates &&
            y >= 0 && y < NumStates &&
            z >= 0 && z < NumStates)
        {
            P_XYZ[x][y][z]++;
        }
        else
        {
            printf("State out of bounds: x=%d y=%d z=%d\n",
                   x, y, z);
            exit(1);
        }
    }

    for (int i = 0; i < NumStates; i++) {
        for (int j = 0; j < NumStates; j++) {
            for (int k = 0; k < NumStates; k++) {
                P_XYZ[i][j][k] /= (double)NumTrials;
            }
        }
    }
}

double independent(int x, int y, int z) {
    return x + y + z;
}

double xor_func(int x, int y, int z) {
    return x ^ y ^ z;
}

double and_func(int x, int y, int z) {
    return x & y & z;
}

double common_cause(int x, int y, int z) {
    return x;
}

//////////////////////
///
///PROBABILITY VECTORS
///
//////////////////////

void gaussian(int NumStates, int NumTrials, double p[NumStates]){

	for( int i =0; i < NumStates; i++){
		p[i] = 0;
	}
	int sum;

	for( int t = 0; t < NumTrials; t++){
		sum = 0;
		
		for(int j =0; j < NumStates; j++){
			sum += (rand() %NumStates);
		}
		int state = sum / NumStates;
		if ( state >=0 && state < NumStates){
			p[sum / NumStates]++;
		}
	}

	for (int k =0; k < NumStates; k++){
		p[k] = p[k] / NumTrials;
	}
}

void independent_distribution(int NumStates, int NumTrials, double P_XYZ[NumStates][NumStates][NumStates])
{
       	for (int i = 0; i < NumStates; i++) {
	       	for (int j = 0; j < NumStates; j++) {
			for (int k = 0; k < NumStates; k++) {
				P_XYZ[i][j][k] = 0.0;
			}
		}
	}


	for( int t = 0; t < NumTrials; t++){

		int x = rand()%NumStates;
		int z = rand()%NumStates;
		int y = rand()%NumStates;

		P_XYZ[x][y][z]++;
	}
    	for (int i = 0; i < NumStates; i++) {
	    	for (int j = 0; j < NumStates; j++) {
			for (int k = 0; k < NumStates; k++) {
			       	P_XYZ[i][j][k] /= (double)NumTrials;
			}
		}
	}
}

void Independent_state_vectors(int len, int NumStates,int *x_vector, int *y_vector,int *z_vector){

        for(int i =0; i < len ; i++){
                x_vector[i] = abs(Z_M(NumStates));
                y_vector[i] = abs(Z_M(NumStates));
                z_vector[i] = abs(Z_M(NumStates));
        }

}

void AND_state_vectors(int len,int NumStates, int *x_vector, int *y_vector,int *z_vector){

	int z = 0;

        for(int i =0; i < len ; i++){
                x_vector[i] = abs(Z_M(NumStates));
                y_vector[i] = abs(Z_M(NumStates));
		z = x_vector[i] & y_vector[i];
                z_vector[i] = abs(z);
        }

}



       
void AND_distribution(int NumTrials, int NumStates, double P_XYZ[NumStates][NumStates][NumStates])
{
    for (int i = 0; i < NumStates; i++) {
        for (int j = 0; j < NumStates; j++) {
            for (int k = 0; k < NumStates; k++) {
                P_XYZ[i][j][k] = 0.0;
            }
        }
    }

    for (int t = 0; t < NumTrials; t++) {

        int x = abs(Z_M(NumStates) % NumStates);
        int y = abs(Z_M(NumStates) %NumStates);
        int z = abs((y & x) %NumStates);

        if (x >= 0 && x < NumStates &&
            y >= 0 && y < NumStates &&
            z >= 0 && z < NumStates)
        {
            P_XYZ[x][y][z]++;
        }
        else
        {
            printf("State out of bounds: x=%d y=%d z=%d\n",
                   x, y, z);
            exit(1);
        }
    }

    for (int i = 0; i < NumStates; i++) {
        for (int j = 0; j < NumStates; j++) {
            for (int k = 0; k < NumStates; k++) {
                P_XYZ[i][j][k] /= (double)NumTrials;
            }
        }
    }
}
    




