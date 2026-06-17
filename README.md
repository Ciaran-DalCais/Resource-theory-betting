# Resource-theory-betting
A short series of programs aimed at deepening my understanding of information theory and gambling.
currently there is only one program which is described below.

# Betting and Entropy

A C program that investigates the relationship between information theory and betting strategies.

The project calculates Shannon entropy, relative entropy (Kullback-Leibler divergence), and wealth growth for two players, Alice and Bob, under different probabilistic models and information structures.

## Overview

This project explores how imperfect information affects betting performance.

The true probability distribution is known as **P**, while Alice and Bob form their own estimates of that distribution. Their estimates are used to construct betting strategies whose performance is evaluated through wealth growth.

The program compares:

* Shannon entropy
* Relative entropy
* Betting wealth growth
* Information sharing between players
* Optimal betting strategies

## Case 1: Gaussian Distribution

A single Gaussian probability distribution, **Pₓ**, is generated.

* Bob forms an estimate **Q_B** by introducing an arbitrary error into **Pₓ**.
* Alice forms an estimate **Q_A** using:

  * the true distribution **Pₓ**
  * Bob's estimate **Q_B**
  * an error parameter
  * a confidence weighting that determines how much she trusts Bob

An additional optimal estimate, **Op**, is computed using:

* the true distribution **Pₓ**
* a risk-aversion parameter β

For each estimate, the program computes:

* Shannon entropy
* Relative entropy
* Wealth growth in a betting game

The results are then compared.

## Case 2: Tripartite Distributions

The program studies four tripartite probability distributions:

1. Independent distribution
2. Markov chain: Z → Y → X
3. XOR distribution: Z = X ⊕ Y
4. AND distribution: Z = X ∧ Y

Information available to each player:

* Alice observes **Pₓ**
* Bob observes **Pᵧ**
* The true betting distribution is **P_z**

Both players can observe each other's initial betting vectors and adjust their own strategies accordingly.

For each distribution, the program computes and compares:

* Shannon entropy
* Relative entropy
* Wealth growth

## Case 3: Sequence Betting Game

The same four tripartite distributions are examined in the asymptotic setting where sequences

(xⁿ, yⁿ, zⁿ)

are drawn from the joint distribution P_xyz.

The objective is to determine the value of the betting game and analyze how information available to Alice and Bob affects long-term wealth growth.

## Project Structure

```text
src/
├── main.c
├── matrix_functions.c
├── matrix_functions.h
├── probability_functions.c
├── probability_functions.h
├── resource_functions.c
├── resource_functions.h
└── Makefile
```

## Requirements

* GCC
* GNU Make
* Standard C library
* Math library (`libm`)

## Build

```bash
cd src
make
```

## Run

```bash
./main
```

## Clean Build Files

```bash
make clean
```

## Topics

* Information Theory
* Shannon Entropy
* Relative Entropy (KL Divergence)
* Kelly Betting
* Probability Theory
* Game Theory
* Decision Making Under Uncertainty

## License

This project is licensed under the MIT License. See the LICENSE file for details.
