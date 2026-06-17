#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<math.h>
#include "resource_functions.h"
#include "probability_functions.h"


int main(){

	int choice;
	srand(time(NULL));

	printf("BETTING AND ENTROPY\n");

	printf("This program calculates the Shannon entropy, relative entropy and wealth growth of two players, Alice and Bob.\n");
	printf("There are 4 cases which are considered\n");

	printf("\n");

	printf("The 1st considers a single Gausian probability distribution, P_X. Bob's estimation of the probability is calculated from P_X with some arbitary error rate, denoted Q_B.\n");
	printf("Alice's estimation of the probability is calculated from P_X and Q_B, also with an arbitary error rate but also a confidence weight (how confident she is in Bob's estimation).\n");
	printf("Alice's estimation is denoted Q_A.\n");
	printf("An optimal version of Alice's estimation is also calculated, this time with only reference to P_X and a risk adversion factor beta.\n");
	printf("The optimal estimation is denoted Op.\n");
	printf("Their respective Shannon entropy, relative entropy and their wealth growth in a betting game are calculated and compaired.\n");

	printf("\n");

	printf("The 2nd case compares 4 tripartite distributions P_XYZ, an independent distrbution, the Markov chain Z -> Y -> X, an XOR distrbution (z = x^y) and an AND distribution (z = x & y).\n");
        printf("Alice has access to P_X, Bob has access to P_Y and the true distribution which they bet on is P_Z.\n");
	printf("Alice and Bob are both able to see original betting vector of the other and calculate their own optimal vectors.\n");
        printf("In a similar mannar to the first case their shannon entropy, relative entropy and the wealth growth is calculated and compaired for each distribution.\n");

	printf("\n");

	printf("The 3rd case also compares the 4 tripartite distributions from above, however it seeks to calculate the value of the game in the case where a sequence (x^n, y^n, z^n) is drawn from P_XYZ.\n");

	printf("\n");


	printf("\n");

	printf("Enter an integer from 1-3 to choose case.\n");
	scanf("%d", &choice);
	printf("you have chosen %d.\n", choice);

	if ( choice > 3 || choice < 1){
		printf("Invalid choice.\n");
		return -1;
	}

	switch(choice){
		case 1:{
			//User Inputs
			int NumStates;
			double error;
			double beta;

			printf("Enter the number of states.\n");
			scanf("%d",&NumStates);
			if( NumStates > 64){
				printf("Thas a bit to many states try again.");
				return -1;
			}

			printf("Enter the Alice and Bob's error rate as a number between 0 and 1.\n");
			scanf("%lf", &error);
			if(error >= 1 || error <= 0){
				printf("Invalid error rate.\n");
				return -1;
			}

			printf("Enter Alice's risk adversion as a number between 0 and 1.\n");
			scanf("%lf", &beta);
			if (beta <= 0 || beta >= 1) {
				printf("Invalid risk adversion.\n");
				return -1;
			}

			//Initilise vectors

			double *P_X = malloc( NumStates * sizeof(double));
			double *Q_B = malloc( NumStates * sizeof(double));
			double *Q_A = malloc( NumStates * sizeof(double));
			double *Op = malloc( NumStates * sizeof(double));

			//Generate probability distribution 

			gaussian(NumStates, 10000, P_X);

			//Calculate Q_B, Q_A, Op

			double confidence = 1.0 -beta;

			Odds_vector(P_X, error, Q_B, NumStates);
			Alice_Bet(P_X, Q_B, error, confidence,NumStates, Q_A);
			Optimal_Bet_vector(beta, P_X, Q_B, Op, NumStates);

			//Calculate Shannon entropy, Relative entropy and wealth ratio

			double shannon_p = ShannonEntropy(P_X, NumStates);
			double shannon_b = ShannonEntropy(Q_B, NumStates);
			double shannon_a = ShannonEntropy(Q_A, NumStates);
			double shannon_o = ShannonEntropy(Op, NumStates);

			double relative_ab = RelativeEntropy(Q_A, Q_B, NumStates);
			double relative_pa = RelativeEntropy(P_X, Q_A, NumStates);
			double relative_pb = RelativeEntropy(P_X, Q_B, NumStates);
			double relative_po = RelativeEntropy(P_X, Op, NumStates);
			double relative_oa = RelativeEntropy(Op, Q_A, NumStates);

			double wab = WealthRatio(Q_A,Q_B,P_X,NumStates,10*NumStates);
			double wob = WealthRatio(Op ,Q_B,P_X,NumStates,10*NumStates);

			//print the results
			
			printf("\n");

			print_vec(NumStates, P_X, "Probability vector");
			printf("The Probability vector has shannon entropy of %lf.\n", shannon_p);
			printf("\n");
			print_vec(NumStates, Q_B, "Bob's distribution");
			printf("Bob's distribution has shannon entropy %lf.\n", shannon_b);
			printf("\n");
			print_vec(NumStates, Q_A, "Alice's distribution");
			printf("Alice's distribution has shannon entropy %lf.\n", shannon_a);
			printf("\n");
			print_vec(NumStates, Op, "Alice's optimal distribution");
			printf("Alice's optimal distribution has shannon entropy %lf.\n", shannon_o);

			printf("\n");

			printf("The relative entropy between Alice and Bob is %lf.\n", relative_ab);
			printf("The relative entropy between the probability vector and Bob is %lf.\n", relative_pb);
			printf("The relative entropy between the probability vector and Alice is %lf.\n", relative_pa);
			printf("The relative entropy between the probability vector and Alice's optimal vector is %lf.\n", relative_po);
			printf("The relative entropy between Alice's two distributions is %lf.\n", relative_oa);

			printf("\n");

			printf("If Alice and Bob play against each other (with Bob being the bookie and Alice the gambler) the rate of growth of Alice's wealth over %d rounds is %lf.\n", 10*NumStates, wab);
			printf("If Alice uses her optimal distribution then her rate of growth over %d rounds is instead %lf.\n", 10*NumStates, wob);

			free(P_X);
			free(Q_B);
			free(Q_A);
			free(Op);

			return 0;
		       

			break;
		       }

		case 2:{
		       	//User Inputs
                        int NumStates1;
			int p;
                        double error1;
                        double beta1;

                        printf("Enter the number of bits (to get the binary state space).\n");
                        scanf("%d",&p);

			if ( sizeof(p) != sizeof(int)){
				printf("Invalid. It must be an integer");
				return -1;
			}

			if (p > 6){
				printf("This is a bit too many states. Try again\n");
				return -1;
			}

			NumStates1 = pow(2,p);

                        printf("Enter the Alice and Bob's error rate as a number between 0 and 1.\n");
                        scanf("%lf", &error1);
                        if(error1 >= 1 || error1 <= 0){
                                printf("Invalid error rate.\n");
                                return -1;
                        }

                        printf("Enter Alice's risk adversion as a number between 0 and 1.\n");
                        scanf("%lf", &beta1);
                        if (beta1 <= 0 || beta1 >= 1) {
                                printf("Invalid risk adversion.\n");
                                return -1;
                        }

			//Initilise matrices and vectors

			double (*P_XYZI)[NumStates1][NumStates1] = malloc(NumStates1*sizeof(*P_XYZI));
			double (*P_XYZM)[NumStates1][NumStates1] = malloc(NumStates1*sizeof(*P_XYZI));
			double (*P_XYZxor)[NumStates1][NumStates1] = malloc(NumStates1*sizeof(*P_XYZI));
			double (*P_XYZA)[NumStates1][NumStates1] = malloc(NumStates1*sizeof(*P_XYZI));

			double *P_XI = malloc(NumStates1*sizeof(double));
			double *P_YI = malloc(NumStates1*sizeof(double));
			double *P_ZI = malloc(NumStates1*sizeof(double));

			double *P_XM = malloc(NumStates1*sizeof(double));
			double *P_YM = malloc(NumStates1*sizeof(double));
			double *P_ZM = malloc(NumStates1*sizeof(double));

			double *P_Xx = malloc(NumStates1*sizeof(double));
			double *P_Yx = malloc(NumStates1*sizeof(double));
			double *P_Zx = malloc(NumStates1*sizeof(double));

			double *P_XA = malloc(NumStates1*sizeof(double));
			double *P_YA = malloc(NumStates1*sizeof(double));
			double *P_ZA = malloc(NumStates1*sizeof(double));

			double *Q_BI = malloc(NumStates1*sizeof(double));
			double *Q_BM = malloc(NumStates1*sizeof(double));
			double *Q_Bx = malloc(NumStates1*sizeof(double));
			double *Q_BA = malloc(NumStates1*sizeof(double));

			double *Q_AI = malloc(NumStates1*sizeof(double));
			double *Q_AM = malloc(NumStates1*sizeof(double));
			double *Q_Ax = malloc(NumStates1*sizeof(double));
			double *Q_AA = malloc(NumStates1*sizeof(double));

			double *OApI = malloc(NumStates1*sizeof(double));
			double *OApM = malloc(NumStates1*sizeof(double));
			double *OApx = malloc(NumStates1*sizeof(double));
			double *OApA = malloc(NumStates1*sizeof(double));

			double *OBpI = malloc(NumStates1*sizeof(double));
			double *OBpM = malloc(NumStates1*sizeof(double));
			double *OBpx = malloc(NumStates1*sizeof(double));
			double *OBpA = malloc(NumStates1*sizeof(double));

			//Calculate the probability matrixes

			independent_distribution(NumStates1,100, P_XYZI);
			markov_distribution(100, NumStates1, P_XYZM, 10, 10); // percentage error of 10%
                        XOR_distribution(100, NumStates1, P_XYZxor);
			AND_distribution(100, NumStates1, P_XYZA);

			//Calculating the P_X,P_Y,P_Z

			P_X( NumStates1, P_XYZI, P_XI);
			P_Y( NumStates1, P_XYZI, P_YI);
			P_Z( NumStates1, P_XYZI, P_ZI);

			P_X( NumStates1, P_XYZM, P_XM);
			P_Y( NumStates1, P_XYZM, P_YM);
			P_Z( NumStates1, P_XYZM, P_ZM);

			P_X( NumStates1, P_XYZxor, P_Xx);
			P_Y( NumStates1, P_XYZxor, P_Yx);
			P_Z( NumStates1, P_XYZxor, P_Zx);

			P_X( NumStates1, P_XYZA, P_XA);
			P_Y( NumStates1, P_XYZA, P_YA);
			P_Z( NumStates1,P_XYZA, P_ZA);

			//Calculate Alice and Bob's probability vectors:

			Odds_vector(P_XI, error1, Q_AI, NumStates1);
			Odds_vector(P_YI, error1, Q_BI, NumStates1);
			Optimal_Bet_vector(beta1, P_XI, Q_BI, OApI, NumStates1);
			Optimal_Bet_vector(beta1, P_YI, Q_AI, OBpI, NumStates1);

			Odds_vector(P_XM, error1, Q_AM, NumStates1);
			Odds_vector(P_YM, error1, Q_BM, NumStates1);
			Optimal_Bet_vector(beta1, P_XM, Q_BM, OApM, NumStates1);
			Optimal_Bet_vector(beta1, P_YM, Q_AM, OBpM, NumStates1);

			Odds_vector(P_Xx, error1, Q_Ax, NumStates1);
			Odds_vector(P_Yx, error1, Q_Bx, NumStates1);
			Optimal_Bet_vector(beta1, P_Xx, Q_Bx, OApx, NumStates1);
			Optimal_Bet_vector(beta1, P_Yx, Q_Ax, OBpx, NumStates1);

			Odds_vector(P_XA, error1, Q_AA, NumStates1);
			Odds_vector(P_YA, error1, Q_BA, NumStates1);
			Optimal_Bet_vector(beta1, P_XA, Q_BA, OApA, NumStates1);
			Optimal_Bet_vector(beta1, P_YA, Q_AA, OBpA, NumStates1);

			//Calculating Shannon entropy and relative entropy

                        //double shannon_pxi = ShannonEntropy(P_XI, NumStates1);
                        double shannon_pzi = ShannonEntropy(P_ZI, NumStates1);
                        //double shannon_pyi = ShannonEntropy(P_YI, NumStates1);
                        double shannon_bi = ShannonEntropy(Q_BI, NumStates1);
                        double shannon_ai = ShannonEntropy(Q_AI, NumStates1);
                        double shannon_oai = ShannonEntropy(OApI, NumStates1);
                        //double shannon_obi = ShannonEntropy(OBpI, NumStates1);

                        double relative_abi = RelativeEntropy(Q_AI, Q_BI, NumStates1);
                        double relative_pai = RelativeEntropy(P_ZI, Q_AI, NumStates1);
                        double relative_pbi = RelativeEntropy(P_ZI, Q_BI, NumStates1);
                        double relative_poi = RelativeEntropy(P_ZI, OApI, NumStates1);
                        double relative_oabi = RelativeEntropy(OApI, OBpI, NumStates1);

                        double wabi = WealthRatio(Q_AI,Q_BI,P_ZI,NumStates1,10*NumStates1);
                        double woabi = WealthRatio(OApI ,Q_BI,P_ZI,NumStates1,10*NumStates1);
                        //double woaobi = WealthRatio(OApI ,OBpI,P_ZI,NumStates1,10*NumStates1);
                        double wobi = WealthRatio(Q_AI ,OBpI,P_ZI,NumStates1,10*NumStates1);



                        //double shannon_pxm = ShannonEntropy(P_XM, NumStates1);
                        double shannon_pzm = ShannonEntropy(P_ZM, NumStates1);
                        //double shannon_pym = ShannonEntropy(P_YM, NumStates1);
                        double shannon_bm = ShannonEntropy(Q_BM, NumStates1);
                        double shannon_am = ShannonEntropy(Q_AM, NumStates1);
                        double shannon_oam = ShannonEntropy(OApM, NumStates1);
                        //double shannon_obm = ShannonEntropy(OBpM, NumStates1);

                        double relative_abm = RelativeEntropy(Q_AM, Q_BM, NumStates1);
                        double relative_pam = RelativeEntropy(P_ZM, Q_AM, NumStates1);
                        double relative_pbm = RelativeEntropy(P_ZM, Q_BM, NumStates1);
                        double relative_pom = RelativeEntropy(P_ZM, OApM, NumStates1);
                        double relative_oabm = RelativeEntropy(OApM, OBpM, NumStates1);

                        double wabm = WealthRatio(Q_AM,Q_BM,P_ZM,NumStates1,10*NumStates1);
                        double wobm = WealthRatio(OApM ,Q_BM,P_ZM,NumStates1,10*NumStates1);
                        //double woabm = WealthRatio(OApM ,OBpM,P_ZM,NumStates1,10*NumStates1);
                        double wobbm = WealthRatio(Q_AM ,OBpM,P_ZM,NumStates1,10*NumStates1);



                       // double shannon_pxx = ShannonEntropy(P_Xx, NumStates1);
                        double shannon_pzx = ShannonEntropy(P_Zx, NumStates1);
                        //double shannon_pyx = ShannonEntropy(P_Yx, NumStates1);
                        double shannon_bx = ShannonEntropy(Q_Bx, NumStates1);
                        double shannon_ax = ShannonEntropy(Q_Ax, NumStates1);
                        double shannon_oax = ShannonEntropy(OApx, NumStates1);
                        //double shannon_obx = ShannonEntropy(OBpx, NumStates1);

                        double relative_abx = RelativeEntropy(Q_Ax, Q_Bx, NumStates1);
                        double relative_pax = RelativeEntropy(P_Zx, Q_Ax, NumStates1);
                        double relative_pbx = RelativeEntropy(P_Zx, Q_Bx, NumStates1);
                        double relative_pox = RelativeEntropy(P_Zx, OApx, NumStates1);
                        double relative_oabx = RelativeEntropy(OApx, OBpx, NumStates1);

                        double wabx = WealthRatio(Q_Ax,Q_Bx,P_Zx,NumStates1,10*NumStates1);
                        double wobx = WealthRatio(OApx ,Q_Bx,P_Zx,NumStates1,10*NumStates1);
                        //double woabx = WealthRatio(OApx ,OBpx,P_Zx,NumStates1,10*NumStates1);
                        double wobbx = WealthRatio(Q_Ax ,OBpx,P_Zx,NumStates1,10*NumStates1);



                        //double shannon_pxa = ShannonEntropy(P_XA, NumStates1);
                        double shannon_pza = ShannonEntropy(P_ZA, NumStates1);
                        //double shannon_pya = ShannonEntropy(P_YA, NumStates1);
                        double shannon_ba = ShannonEntropy(Q_BA, NumStates1);
                        double shannon_aa = ShannonEntropy(Q_AA, NumStates1);
                        double shannon_oaa = ShannonEntropy(OApA, NumStates1);
                        //double shannon_oba = ShannonEntropy(OBpA, NumStates1);

                        double relative_aba = RelativeEntropy(Q_AA, Q_BA, NumStates1);
                        double relative_paa = RelativeEntropy(P_ZA, Q_AA, NumStates1);
                        double relative_pba = RelativeEntropy(P_ZA, Q_BA, NumStates1);
                        double relative_poa = RelativeEntropy(P_ZA, OApA, NumStates1);
                        double relative_oaba = RelativeEntropy(OApA, OBpA, NumStates1);

                        double waba = WealthRatio(Q_AA,Q_BA,P_ZA,NumStates1,10*NumStates1);
                        //double woba = WealthRatio(OApA ,Q_BA,P_ZA,NumStates1,10*NumStates1);
                        double woaba = WealthRatio(OApA ,OBpA,P_ZA,NumStates1,10*NumStates1);
                        double wobba = WealthRatio(Q_AA ,OBpA,P_ZA,NumStates1,10*NumStates1);


                        //print the results

                        printf("\n");

			//INDEPENDENT PROBABILITY

			printf("INDEPENDENT TRIPARTITE PROBABILITY DISTRIBUTION.\n");

                        print_vec(NumStates1, P_XI, "Independent Probability");
                        printf("The independent z probability vector has shannon entropy of %lf.\n", shannon_pzi);
                        printf("\n");
                        print_vec(NumStates1, Q_BI, "Bob's independent distribution");
                        printf("Bob's distribution has shannon entropy %lf.\n", shannon_bi);
                        printf("\n");
                        print_vec(NumStates1, Q_AI, "Alice's independent distribution");
                        printf("Alice's independent distribution has shannon entropy %lf.\n", shannon_ai);
                        printf("\n");
                        print_vec(NumStates1, OApI, "Alice's optimal independent distribution");
                        printf("Alice's optimal independent distribution has shannon entropy %lf.\n", shannon_oai);

                        printf("\n");

                        printf("The relative entropy between Alice and Bob is %lf.\n for the independent case", relative_abi);
                        printf("The relative entropy between the z probability vector and Bob is %lf.\n", relative_pbi);
                        printf("The relative entropy between the z probability vector and Alice is %lf.\n", relative_pai);
                        printf("The relative entropy between the z probability vector and Alice's optimal vector is %lf.\n", relative_poi);
                        printf("The relative entropy between Alice's optimal bet and Bob's is %lf.\n", relative_oabi);

                        printf("\n");

                        printf("If Alice and Bob play against each other (with Bob being the bookie and Alice the gambler) the rate of growth of Alice's wealth over %d rounds is\n:", 10*NumStates1);
			printf(" Alice's original betting vector vs Bob's original betting vector: %lf\n", wabi);
			printf(" Alice's optimal betting vector vs Bob's original betting vector: %lf \n", woabi);
			printf(" Alice's original betting vector vs Bob's optimal betting vector: %lf \n", wobi);


                        printf("\n");

			//MARKOV CHAIN

			printf("MARKOV CHAIN Z->Y->X TRIPARTITE PROBABILITY DISTRIBUTION.\n");

                        print_vec(NumStates1, P_XI, "Independent Probability");
                        printf("The Markov z  probability vector has shannon entropy of %lf.\n", shannon_pzm);
                        printf("\n");
                        print_vec(NumStates1, Q_BM, "Bob's Markov distribution");
                        printf("Bob's distribution has shannon entropy %lf.\n", shannon_bm);
                        printf("\n");
                        print_vec(NumStates1, Q_AM, "Alice's Markov distribution");
                        printf("Alice's Markov distribution has shannon entropy %lf.\n", shannon_am);
                        printf("\n");
                        print_vec(NumStates1, OApI, "Alice's optimal Markov distribution");
                        printf("Alice's optimal Markov distribution has shannon entropy %lf.\n", shannon_oam);

                        printf("\n");

                        printf("The relative entropy between Alice and Bob is %lf.\n for the Markov case", relative_abm);
                        printf("The relative entropy between the z probability vector and Bob is %lf.\n", relative_pbm);
                        printf("The relative entropy between the z probability vector and Alice is %lf.\n", relative_pam);
                        printf("The relative entropy between the z probability vector and Alice's optimal vector is %lf.\n", relative_pom);
                        printf("The relative entropy between Alice optimal distribution and Bob's is %lf.\n", relative_oabm);

                        printf("\n");

                        printf("If Alice and Bob play against each other (with Bob being the bookie and Alice the gambler) the rate of growth of Alice's wealth over %d rounds is:\n", 10*NumStates1);
			printf(" Alice's original betting vector vs Bob's original betting vector: %lf\n", wabm);
			printf(" Alice's optimal betting vector vs Bob's original betting vector: %lf \n", wobm);
			printf(" Alice's original betting vector vs Bob's optimal betting vector: %lf \n", wobbm);


                        printf("\n");

			//XOR

			printf("XOR TRIPARTITE PROBABILITY DISTRIBUTION.\n");

                        print_vec(NumStates1, P_ZI, "XOR Z  Probability");
                        printf("The XOR Z probability vector has shannon entropy of %lf.\n", shannon_pzx);
                        printf("\n");
                        print_vec(NumStates1, Q_Bx, "Bob's XOR distribution");
                        printf("Bob's distribution has shannon entropy %lf.\n", shannon_bx);
                        printf("\n");
                        print_vec(NumStates1, Q_Ax, "Alice's XOR distribution");
                        printf("Alice's XOR distribution has shannon entropy %lf.\n", shannon_ax);
                        printf("\n");
                        print_vec(NumStates1, OApx, "Alice's optimal XOR distribution");
                        printf("Alice's optimal XOR distribution has shannon entropy %lf.\n", shannon_oax);

                        printf("\n");

                        printf("The relative entropy between Alice and Bob is %lf.\n for the XOR case", relative_abx);
                        printf("The relative entropy between the z probability vector and Bob is %lf.\n", relative_pbx);
                        printf("The relative entropy between the z probability vector and Alice is %lf.\n", relative_pax);
                        printf("The relative entropy between the z probability vector and Alice's optimal vector is %lf.\n", relative_pox);
                        printf("The relative entropy between Alice optimal distribution and Bob's is %lf.\n", relative_oabx);

                        printf("\n");

                        printf("If Alice and Bob play against each other (with Bob being the bookie and Alice the gambler) the rate of growth of Alice's wealth over %d rounds is:\n", 10*NumStates1);
			printf(" Alice's original betting vector vs Bob's original betting vector: %lf\n", wabx);
			printf(" Alice's optimal betting vector vs Bob's original betting vector: %lf \n", wobx);
			printf(" Alice's original betting vector vs Bob's optimal betting vector: %lf \n", wobbx);

                        printf("\n");

			//AND

			printf("AND TRIPARTITE PROBABILITY DISTRIBUTION.\n");

                        print_vec(NumStates1, P_ZA, "AND Probability");
                        printf("The Markov probability vector has shannon entropy of %lf.\n", shannon_pza);
                        printf("\n");
                        print_vec(NumStates1, Q_BA, "Bob's AND distribution");
                        printf("Bob's distribution has shannon entropy %lf.\n", shannon_ba);
                        printf("\n");
                        print_vec(NumStates1, Q_AA, "Alice's AND distribution");
                        printf("Alice's AND distribution has shannon entropy %lf.\n", shannon_aa);
                        printf("\n");
                        print_vec(NumStates1, OApI, "Alice's optimal AND distribution");
                        printf("Alice's optimal AND distribution has shannon entropy %lf.\n", shannon_oaa);

                        printf("\n");

                        printf("The relative entropy between Alice and Bob is %lf.\n for the AND case", relative_aba);
                        printf("The relative entropy between the z probability vector and Bob is %lf.\n", relative_pba);
                        printf("The relative entropy between the z probability vector and Alice is %lf.\n", relative_paa);
                        printf("The relative entropy between the z probability vector and Alice's optimal vector is %lf.\n", relative_poa);
                        printf("The relative entropy between Alice optimal distribution and Bob's is %lf.\n", relative_oaba);

                        printf("\n");

                        printf("If Alice and Bob play against each other (with Bob being the bookie and Alice the gambler) the rate of growth of Alice's wealth over %d rounds is:\n", 10*NumStates1);
			printf(" Alice's original betting vector vs Bob's original betting vector: %lf\n", waba);
			printf(" Alice's optimal betting vector vs Bob's original betting vector: %lf \n", woaba);
			printf(" Alice's original betting vector vs Bob's optimal betting vector: %lf \n", wobba);

			free(P_XYZI);
			free(P_XYZM);
			free(P_XYZxor);
			free(P_XYZA);

			free(P_XI);
			free(P_YI);
			free(P_ZI);

			free(P_XM);
			free(P_YM);
			free(P_ZM);

			free(P_Xx);
			free(P_Yx);
			free(P_Zx);

			free(P_XA);
			free(P_YA);
			free(P_ZA);

			free(Q_BI);
			free(Q_BM);
			free(Q_Bx);
			free(Q_BA);

			free(Q_AI);
			free(Q_AM);
			free(Q_Ax);
			free(Q_AA);

			free(OBpI);
			free(OBpM);
			free(OBpx);
			free(OBpA);

			free(OApI);
			free(OApM);
			free(OApx);
			free(OApA);

			break;
		       }

		case 3:{
		       //User Inputs
                        int NumStates;
                        int len;
			int p;
                        

                        printf("Enter the number of bits(to get the state space).\n");
                        scanf("%d",&p);

                        if ( sizeof(p) != sizeof(int)){
                                printf("Invalid. It must be an integer");
                                return -1;
                        }

			if (p > 6 ){
				printf("To many bits. Try again\n");
				return -1;
			}


                        NumStates = pow(2,p);

                        printf("Enter the lenght of the string x^n, y^n, z^n.\n");
                        scanf("%d", &len);
                        if(sizeof(len) != sizeof(int) || len <= 0){
                                printf("Invalid lenght. It must be a postive, non-zero integer\n");
                                return -1;
                        }

                        //Allocate memory for vectors and matrices

			//Probability matrices
                        double (*P_XYZI)[NumStates][NumStates] = malloc(NumStates*sizeof(*P_XYZI));
                        double (*P_XYZM)[NumStates][NumStates] = malloc(NumStates*sizeof(*P_XYZI));
                        double (*P_XYZxor)[NumStates][NumStates] = malloc(NumStates*sizeof(*P_XYZI));
                        double (*P_XYZA)[NumStates][NumStates] = malloc(NumStates*sizeof(*P_XYZI));
                        
			//reduced probability matrices
			double (*P_XZI)[NumStates] = malloc(NumStates * sizeof(*P_XZI));
			double (*P_YZI)[NumStates] = malloc(NumStates * sizeof(*P_YZI));

			double (*P_XZM)[NumStates] = malloc(NumStates * sizeof(*P_XZM));
			double (*P_YZM)[NumStates] = malloc(NumStates * sizeof(*P_YZM));

			double (*P_XZx)[NumStates] = malloc(NumStates * sizeof(*P_XZx));
			double (*P_YZx)[NumStates] = malloc(NumStates * sizeof(*P_XZx));

			double (*P_XZA)[NumStates] = malloc(NumStates * sizeof(*P_XZA));
			double (*P_YZA)[NumStates] = malloc(NumStates * sizeof(*P_XZA));
                        
			//String vectors

			int *XI = malloc(len * sizeof(int));
			int *YI = malloc(len * sizeof(int));
			int *ZI = malloc(len * sizeof(int));

		        int *XM = malloc(len * sizeof(int));
			int *YM = malloc(len * sizeof(int));
			int *ZM = malloc(len * sizeof(int));

			int *Xx = malloc(len * sizeof(int));
			int *Yx = malloc(len * sizeof(int));
			int *Zx = malloc(len * sizeof(int));

			int *XA = malloc(len * sizeof(int));
			int *YA = malloc(len * sizeof(int));
			int *ZA = malloc(len * sizeof(int));

			//Alphabet matrix and vector

			int (*alphabetmatrix)[NumStates] = malloc(NumStates * sizeof(*alphabetmatrix));
			int *alphabet_vector = malloc(NumStates * sizeof(int));

			//Initalise Probability matrices
                        independent_distribution(NumStates,100, P_XYZI);
                        markov_distribution(100, NumStates, P_XYZM, 10, 10); // percentage error of 10%
                        XOR_distribution(100, NumStates, P_XYZxor);
                        AND_distribution(100, NumStates, P_XYZA);

			//Calculate reduced probability matrices
			
			P_XZ_matrix(NumStates, P_XYZI, P_XZI);
			P_YZ_matrix(NumStates, P_XYZI, P_YZI);


			P_XZ_matrix(NumStates, P_XYZM, P_XZM);
			P_YZ_matrix(NumStates, P_XYZM, P_YZM);

			P_XZ_matrix(NumStates, P_XYZxor, P_XZx);
			P_YZ_matrix(NumStates, P_XYZxor, P_YZx);

			P_XZ_matrix(NumStates, P_XYZA, P_XZA);
			P_YZ_matrix(NumStates, P_XYZA, P_YZA);

			//Generate strings
			

			Independent_state_vectors(len, NumStates,XI,YI, ZI);
			markov_state_vectors_3(len, NumStates, XM, YM, ZM, 10, 10);
			XOR_state_vectors(len, NumStates, Xx, Yx, Zx);
			AND_state_vectors(len , NumStates, XA, YA, ZA);

			//Calculate alphabet vector and matrix

			for (int i =0; i < NumStates; i++){
				alphabet_vector[i] = i;
			}

			alphabet_matrix( alphabet_vector, NumStates, alphabetmatrix);

			//Calculate The value of the game of Alice and Bob and Alice's payoff under outcome z^n
			
			double VGI = the_value_of_the_game( XI, YI, ZI, len, NumStates, P_YZI, P_XZI, alphabet_vector, alphabetmatrix);
		        double ApI = ad_payoff( XI, YI, ZI, len, NumStates, P_YZI, P_XZI, alphabet_vector, alphabetmatrix);
		        double JpI = ad_payoff_joint( XI, YI, ZI, len, NumStates, P_YZI, P_XZI, alphabet_vector, alphabetmatrix);

			
			
			double VGM = the_value_of_the_game( XM, YM, ZM, len, NumStates, P_YZM, P_XZM, alphabet_vector, alphabetmatrix);
		        double ApM = ad_payoff( XM, YM, ZM, len, NumStates, P_YZM, P_XZM, alphabet_vector, alphabetmatrix);
		        double JpM = ad_payoff_joint( XM, YM, ZM, len, NumStates, P_YZM, P_XZM, alphabet_vector, alphabetmatrix);

			double VGX = the_value_of_the_game( Xx, Yx, Zx, len, NumStates, P_YZx, P_XZx, alphabet_vector, alphabetmatrix);
		        double ApX = ad_payoff( Xx, Yx, Zx, len, NumStates, P_YZx, P_XZx, alphabet_vector, alphabetmatrix);
		        double JpX = ad_payoff_joint( Xx, Yx, Zx, len, NumStates, P_YZx, P_XZx, alphabet_vector, alphabetmatrix);
			

			double VGA = the_value_of_the_game( XA, YA, ZA, len, NumStates, P_YZA, P_XZA, alphabet_vector, alphabetmatrix);
		        double ApA = ad_payoff( XA, YA, ZA, len, NumStates, P_YZA, P_XZA, alphabet_vector, alphabetmatrix);
		        double JpA = ad_payoff_joint( XA, YA, ZA, len, NumStates, P_YZA, P_XZA, alphabet_vector, alphabetmatrix);

			double answerI[4];
			double answerM[4];
			double answerx[4];
			double answerA[4];

			combined_payoff( XA, YA, ZA, len, NumStates, P_YZA, P_XZA, alphabet_vector, alphabetmatrix, answerA);
			combined_payoff( XI, YI, ZI, len, NumStates, P_YZI, P_XZI, alphabet_vector, alphabetmatrix, answerI);
			combined_payoff( Xx, Yx, Zx, len, NumStates, P_YZx, P_XZx, alphabet_vector, alphabetmatrix, answerx);
			combined_payoff( XM, YM, ZM, len, NumStates, P_YZM, P_XZM, alphabet_vector, alphabetmatrix, answerM);

			//printing the results

			/////////////////////////////////////////////////////////////////Independent case
			//
			printf("\n");
			printf("The Independent Case.\n");
			printf("\n");

			printf("Let us assume that Alice allocates fractions of her wealth to various outcomes based on the conditional probability gotten from the matrix P_XZ.\n");
			print_2D_matrix(NumStates, P_XZI);
			printf("\n");

			printf("Let us assume that Bob allocates fractions of his wealth to various outcomes based on the conditional probability gotten from the matrix P_YZ.\n");
			print_2D_matrix(NumStates, P_YZI);
			printf("\n");

			printf("Alice and Bob are given the following strings.\n");

			print_vecI(len, XI, "The string Alice observes");
			print_vecI(len, YI, "The string Bob observes");

			printf("\n");
			printf("Alice and Bob bet on the outcome z^n. Give the following z^n we calculate the value of the game and Alice's payoff.\n");
			print_vecI(len, ZI, "Outcome");
			printf("\n");

			printf("Multiple function calculation\n");
			printf("The value of the game is %lf.\n", VGI);
			printf("Alice's payoff is %lf.\n",ApI);
			printf("Alice's joint  payoff is %lf.\n",JpI);
			printf("Difference between value of the game times joint payoff and the standard payoff is %lf.\n", ApI - VGI*JpI);
			printf("\n");
			printf("Singe function calculation\n");
			printf("The value of the game is %lf.\n", answerI[2]);
			printf("Alice's payoff is %lf.\n",answerI[0]);
			printf("Alice's joint  payoff is %lf.\n",answerI[1]);
			printf("Difference between value of the game times joint payoff and the standard payoff is %lf.\n", answerI[3]);
			
			

			/////////////////////////////////////////////////////////////Markov Chain
			
			printf("\n");
			printf("The Markov chain Z -> Y -> X Case.\n");
			printf("\n");

			printf("Let us assume that Alice allocates fractions of her wealth to various outcomes based on the conditional probability gotten from the matrix P_XZ.\n");
			print_2D_matrix(NumStates, P_XZM);
			printf("\n");

			printf("Let us assume that Bob allocates fractions of his wealth to various outcomes based on the conditional probability gotten from the matrix P_YZ.\n");
			print_2D_matrix(NumStates, P_YZM);
			printf("\n");

			printf("Alice and Bob are given the following strings.\n");

			print_vecI(len, XM, "The string Alice observes");
			print_vecI(len, YM, "The string Bob observes");

			printf("\n");
			printf("Alice and Bob bet on the outcome z^n. Give the following z^n we calculate the value of the game and Alice's payoff.\n");
			print_vecI(len, ZM, "Outcome");
			printf("\n");

			printf("Multiple function calculation\n");
			printf("The value of the game is %lf.\n", VGM);
			printf("Alice's payoff is %lf.\n",ApM);
			printf("Alice's joint payoff is %lf.\n",JpM);

			printf("Difference between value of the game times joint payoff and the standard payoff is %lf.\n", ApM - VGM*JpM);
			printf("\n");
                        printf("Singe function calculation\n");
                        printf("The value of the game is %lf.\n", answerM[2]);
                        printf("Alice's payoff is %lf.\n",answerM[0]);
                        printf("Alice's joint  payoff is %lf.\n",answerM[1]);
                        printf("Difference between value of the game times joint payoff and the standard payoff is %lf.\n", answerM[3]);


			/////////////////////////////////////////////////////////////XOR CASE

			printf("\n");
			printf("The XOR Case (Z = X^Y).\n");
			printf("\n");

			printf("Let us assume that Alice allocates fractions of her wealth to various outcomes based on the conditional probability gotten from the matrix P_XZ.\n");
			print_2D_matrix(NumStates, P_XZx);
			printf("\n");

			printf("Let us assume that Bob allocates fractions of his wealth to various outcomes based on the conditional probability gotten from the matrix P_YZ.\n");
			print_2D_matrix(NumStates, P_YZx);
			printf("\n");

			printf("Alice and Bob are given the following strings.\n");

			print_vecI(len, Xx, "The string Alice observes");
			print_vecI(len, Yx, "The string Bob observes");

			printf("\n");
			printf("Alice and Bob bet on the outcome z^n. Give the following z^n we calculate the value of the game and Alice's payoff.\n");
			print_vecI(len, Zx, "Outcome");
			printf("\n");

			printf("Multiple function calculation\n");
			printf("The value of the game is %lf.\n", VGX);
			printf("Alice's payoff is %lf.\n",ApX);
			printf("Alice's joint payoff is %lf.\n",JpX);
			
			printf("Difference between value of the game times joint payoff and the standard payoff is %lf.\n", ApX - VGX*JpX);
                        printf("\n");
                        printf("Singe function calculation\n");
                        printf("The value of the game is %lf.\n", answerx[2]);
                        printf("Alice's payoff is %lf.\n",answerx[0]);
                        printf("Alice's joint  payoff is %lf.\n",answerx[1]);
                        printf("Difference between value of the game times joint payoff and the standard payoff is %lf.\n", answerx[3]);

                        ///////////////////////////////////////////////////////////////////////////////AND CASE

			printf("\n");
			printf("The AND Case(Z = X&Y).\n");
			printf("\n");

			printf("Let us assume that Alice allocates fractions of her wealth to various outcomes based on the conditional probability gotten from the matrix P_XZ.\n");
			print_2D_matrix(NumStates, P_XZA);
			printf("\n");

			printf("Let us assume that Bob allocates fractions of his wealth to various outcomes based on the conditional probability gotten from the matrix P_YZ.\n");
			print_2D_matrix(NumStates, P_YZA);
			printf("\n");

			printf("Alice and Bob are given the following strings.\n");

			print_vecI(len, XA, "The string Alice observes");
			print_vecI(len, YA, "The string Bob observes");

			printf("\n");
			printf("Alice and Bob bet on the outcome z^n. Give the following z^n we calculate the value of the game and Alice's payoff.\n");
			print_vecI(len, ZA, "Outcome");
			printf("\n");

			printf("Multiple function calculation\n");
			printf("The value of the game is %lf.\n", VGA);
			printf("Alice's payoff is %lf.\n",ApA);
			printf("Alice's joint payoff is %lf.\n",JpA);
			printf("Difference between value of the game times joint payoff and the standard payoff is %lf.\n", ApA - VGA*JpA);
                        printf("\n");
                        printf("Singe function calculation\n");
                        printf("The value of the game is %lf.\n", answerA[2]);
                        printf("Alice's payoff is %lf.\n",answerA[0]);
                        printf("Alice's joint  payoff is %lf.\n",answerA[1]);
                        printf("Difference between value of the game times joint payoff and the standard payoff is %lf.\n", answerA[3]);

                        //Free memory used
			free(P_XYZI);
			free(P_XYZM);
			free(P_XYZxor);
			free(P_XYZA);

			free(P_XZI);
			free(P_YZI);
			free(P_XZM);
			free(P_YZM);
			free(P_XZx);
			free(P_YZx);
			free(P_XZA);
			free(P_YZA);

			free(XI);
			free(YI);
			free(ZI);

			free(XM);
			free(YM);
			free(ZM);

			free(Xx);
			free(Yx);
			free(Zx);

			free(XA);
			free(YA);
			free(ZA);

			free(alphabetmatrix);
			free(alphabet_vector);
			break;
		       }

		default:
			printf("ERROR:\n");
			return -1;
	}
}


