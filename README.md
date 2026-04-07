# Private Set Intersection (PSI) Research & Implementation

[![Language: C++](https://img.shields.io/badge/Language-C++-blue.svg)](https://isocpp.org/)
[![Language: Python](https://img.shields.io/badge/Language-Python-green.svg)](https://www.python.org/)
[![Protocol: ECDH-OPRF](https://img.shields.io/badge/Protocol-ECDH--OPRF-orange.svg)]()

This repository contains the implementation, experiments, and research data for a **Private Set Intersection (PSI)** protocol based on Elliptic Curve Diffie-Hellman Oblivious Pseudorandom Functions (ECDH-OPRF). 

The primary research focus of this project is mitigating **metadata leakage** (specifically concerning dataset sizes) by applying a power-of-2 padding strategy, measuring the computational overhead and communication costs, and quantifying privacy gains through an entropy-based leakage analysis.

## Table of Contents

- [Overview](#-overview)
- [Project Structure](#-project-structure)
- [Key Features](#-key-features)
- [Prerequisites](#-prerequisites)
- [Implementation Details](#-implementation-details)
- [Experiments & Results](#-experiments--results)
- [Usage (Building & Running)](#-usage-building--running)

## Overview

Private Set Intersection (PSI) allows two parties (e.g., Client and Server) to compute the intersection of their respective sets without revealing any elements that are not in the intersection. However, standard PSI protocols often leak the *sizes* of the datasets being compared. 

This project tackles that metadata leakage by dynamically padding dataset sizes to the nearest power of 2 ($n'$). 
We analyze the resulting tradeoff between **Privacy** (measured in bits of entropy $H(n|n')$) and **Efficiency** (computational/communication overhead ratio $n'/n$).

## Project Structure

- `implementation/src/` — Contains the C++ protocol source code (`Crypto.cpp`, `Protocol.cpp`, `main.cpp`) and the micro-ECC library (`uECC.c`).
- `implementation/src/generate_graphs.py` — Python script for visualizing the tradeoffs.
- `experiments/` — Data, scripts, and logs from performance benchmarking.
- `docs/` and `notes/` — Project notes, theoretical backgrounds, and experimental drafts.
- `paper/` — Final academic paper & reports summarizing the research.

## Key Features

- **Baseline ECDH-OPRF PSI:** A fast and secure protocol utilizing elliptic-curve cryptography.
- **Power-of-2 Padding Strategy:** Advanced obfuscation of the client and server set sizes to preserve cardinality metadata.
- **Micro-ECC Integration:** Utilizes the lightweight `uECC` library for fast elliptic curve calculations.
- **Entropy Analysis:** Quantifies the precise level of privacy gained (in bits) against the incurred overhead.
- **Data Visualization:** Built-in Python scripts (`matplotlib`, `numpy`) to render high-quality tradeoff curves and comparative analyses.

## Prerequisites

Ensure you have the following installed on your system:

*   **C++ Compiler:** `g++` (GCC) with support for C++11 or newer.
*   **Python 3:** Required for recreating data visualizations.
    *   `pip install matplotlib numpy`

## Implementation Details

The implementation involves two primary interaction roles:
1. **Server:** Holds the main datastore, hashes elements to the curve, and applies secret key multiplication.
2. **Client:** Obfuscates elements through blinding factors before securely querying the server.

The core cryptographic operations are abstracted into `Crypto.cpp` and `Protocol.cpp`, providing wrappers over the `uECC` library to handle point validities, Diffie-Hellman derivations, and secure curve formatting.

## Experiments & Results

The code benchmarking tracks and evaluates data simulating various dataset sizes (e.g., $n = 100, 250, 500, 1000, 3000$). We specifically evaluate:
1. **Computation Time vs. Set Size** (Baseline vs. Padded)
2. **Communication Cost vs. Set Size** (Baseline vs. Padded)
3. **Overhead Ratio vs. Entropy** (Privacy-Efficiency tradeoff curve)

To generate the result graphs:
```bash
cd implementation/src
python generate_graphs.py
```
## Usage (Building & Running)
Compile the project using standard g++ commands. Open your terminal in the implementation/src directory:

```bash
# Navigate to the source folder
cd implementation/src
# Compile the baseline protocol
g++ -o main.exe main.cpp Protocol.cpp Crypto.cpp uECC.c -O3
# Run the executable
./main.exe
```
