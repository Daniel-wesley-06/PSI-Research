Complete PSI Architecture
1. System Overview

The system consists of two parties that want to compute the intersection of their datasets without revealing their private inputs. The architecture follows a two-party Private Set Intersection (PSI) model with no trusted third party.

2. Participating Entities
Party 1: Client

Holds a private dataset:
Set A = {x₁, x₂, …, xₙ}

Objective:

Learn which elements are common with the server’s dataset

Without revealing its own elements

Trust assumption:

Semi-honest (follows protocol but curious)

Party 2: Server

Holds a private dataset:
Set B = {y₁, y₂, …, yₘ}

Holds a secret key k for a pseudorandom function (PRF)

Objective:

Assist in computing intersection

Without learning the client’s elements

Trust assumption:

Semi-honest

3. Cryptographic Components Used

Pseudorandom Function (PRF):
A keyed function F(k, ·) known only to the server

Blinding mechanism:
Allows client to hide inputs before sending

Secure randomness:
Generated locally by the client

Secure communication channel

4. Data Representation
Client Side

Raw elements: x

Blinding factor: r

Blinded input: x′

Final PRF output: F(k, x)

Server Side

Secret key: k

Receives: x′

Computes: F(k, x′)

Never sees: x or r

5. Stored and Transmitted Data
Client Stores

Original dataset Set A

Blinding factors for each element

Final PRF outputs

Server Stores

Original dataset Set B

Secret PRF key k

PRF outputs on blinded inputs

Data Transmitted

From Client → Server:

Blinded elements x′

From Server → Client:

PRF results on blinded inputs

⚠️ Raw data is never transmitted

6. Privacy Boundaries (Very Important)
Client Must Never Learn

Server’s secret key k

Any non-intersecting elements of Set B

Server Must Never Learn

Client’s raw elements x

Intersection result

7. Architectural Goal

The architecture ensures that:

Only the intersection is revealed

Non-common elements remain private

No trusted third party is required

All computation is done using encrypted or blinded data