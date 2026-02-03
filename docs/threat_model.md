# Threat Model

## 1. Threat Model Overview

This project analyzes security threats in the context of a **two-party Private Set Intersection (PSI)** protocol between a **Client** and a **Server**. The primary objective of an adversary is to:

- Learn private inputs of the other party, or  
- Influence the correctness of the computed intersection.

The protocol is evaluated under a **semi-honest (honest-but-curious)** adversarial model, where parties follow the protocol specification but attempt to extract additional information from observed data.

---

## 2. Adversarial Assumptions

### 2.1 Semi-Honest Parties

Both the **Client** and **Server** are assumed to:

- Follow the protocol exactly as specified  
- Record all exchanged messages and intermediate computations  
- Attempt to infer additional information from protocol transcripts  

No party deviates from:
- Message formats  
- Computation steps  
- Execution order  

---

### 2.2 Corruption Model

- **Static corruption** is assumed  
- An adversary corrupts a party *before* protocol execution  
- **Single-party corruption** model:
  - At most one party (Client *or* Server) can be corrupted  
  - No collusion between parties is possible  

---

## 3. Assets to Protect

### Client Assets

- Client’s private set \( X \)  
- Size and distribution of elements in \( X \)  
- Non-intersection elements of \( X \)  

### Server Assets

- Server’s private set \( Y \)  
- PRF secret key \( k \)  
- Non-intersection elements of \( Y \)  

---

## 4. Threats Considered

### 4.1 Server Learning Client Inputs

**Threat:**  
The Server attempts to infer raw client inputs \( x_i \) from received protocol messages.

**Mitigation:**
- Client blinds all inputs before transmission  
- PRF is evaluated only on blinded values  
- Discrete logarithm hardness / PRF security prevents inversion  

---

### 4.2 Client Learning Server Inputs

**Threat:**  
The Client attempts to learn elements of \( Y \) beyond the intersection.

**Mitigation:**
- Client only receives PRF outputs  
- PRF secret key remains unknown to the Client  
- Server outputs are shuffled to prevent element linkage  

---

### 4.3 Input Linkability Across Executions

**Threat:**  
Reusing randomness may allow linking inputs across multiple protocol executions.

**Mitigation:**
- Fresh blinding factors are generated for every execution  
- Fresh PRF key per session is recommended  

---

### 4.4 Inference from Output Size

**Threat:**  
Parties infer information from the size of the intersection.

**Mitigation:**
- This leakage is explicitly allowed  
- Intersection size leakage is inherent to basic PSI constructions  

---

## 5. Threats Not Considered (Out of Scope)

The following threats are explicitly excluded from this project:

- Malicious adversaries  
- Active protocol deviation  
- Input poisoning or malformed inputs  
- Side-channel attacks (timing, cache, power)  
- Network-level attacks (MITM, packet injection)  
- Denial-of-Service (DoS) attacks  

These threats are left for future extensions.

---

## 6. Failure Modes and Assumptions

### 6.1 Cryptographic Assumptions

- PRF is computationally secure  
- Hash-to-group behaves as a random oracle  
- Discrete logarithm problem in the group is hard  

If any of these assumptions fail, the privacy guarantees of the protocol break.

---

### 6.2 Implementation Assumptions

- Correct cryptographic randomness generation  
- No reuse of blinding factors  
- Constant-time cryptographic operations (recommended)  

---

## 7. Privacy Guarantees Summary

| Property                     | Client | Server |
|------------------------------|--------|--------|
| Input privacy                | ✅     | ✅     |
| Intersection correctness     | ✅     | ✅     |
| Non-intersection secrecy     | ✅     | ✅     |
| Output size leakage          | ❌ (allowed) | ❌ (allowed) |

---

## 8. Threat Model Limitations

- Does not protect against malicious behavior  
- Does not hide intersection cardinality  
- Does not address multi-party PSI  
- Not resilient to adaptive corruption  

---
