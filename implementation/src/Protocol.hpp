#pragma once
#include "Crypto.hpp"
#include <vector>
#include <string>

// To represent realistic bytes in a normal ECDH-OPRF protocol
const size_t BYTES_PER_POINT = 32;

class Client {
    std::vector<uint64> r_values; 
    std::vector<ECPoint> blinded_set;
    std::vector<ECPoint> unblinded_set;
    std::vector<std::string> raw_set;

public:
    Client(const std::vector<std::string>& dataset);
    
    // Step 1: Blind the elements
    std::vector<ECPoint> blindElements();
    
    // Step 3: Unblind the server responses
    void unblindElements(const std::vector<ECPoint>& server_responses);
    
    // Compute intersection natively given server's processed set
    size_t computeIntersection(const std::vector<ECPoint>& server_set_processed);
    
    // Timing metrics
    double time_blinding_ms;
    double time_unblinding_ms;
    size_t bytes_sent;
};

class Server {
    uint64 secret_key;
    std::vector<std::string> raw_set;

public:
    Server(const std::vector<std::string>& dataset);
    
    // Step 2: Evaluate the OPRF on blinded points
    std::vector<ECPoint> evaluateOPRF(const std::vector<ECPoint>& client_blinded);
    
    // Process server's own set
    std::vector<ECPoint> processOwnSet();
    
    // Timing metrics
    double time_oprf_ms;
    double time_ownset_ms;
    size_t bytes_sent;
};
