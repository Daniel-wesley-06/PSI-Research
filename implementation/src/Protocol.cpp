#include "Protocol.hpp"
#include <chrono>
#include <algorithm>

using namespace std::chrono;

Client::Client(const std::vector<std::string>& dataset) 
    : raw_set(dataset), time_blinding_ms(0), time_unblinding_ms(0), bytes_sent(0) {}

std::vector<ECPoint> Client::blindElements() {
    auto start = high_resolution_clock::now();
    
    blinded_set.clear();
    r_values.clear();
    blinded_set.reserve(raw_set.size());
    r_values.reserve(raw_set.size());
    
    for (const auto& item : raw_set) {
        ECPoint Hx = Crypto::hashToCurve(item);
        uint64 r = Crypto::randomScalar();
        r_values.push_back(r);
        blinded_set.push_back(Crypto::pointMultiply(Hx, r));
    }
    
    auto end = high_resolution_clock::now();
    time_blinding_ms = duration<double, std::milli>(end - start).count();
    
    // Simulate bytes sent to server
    bytes_sent += blinded_set.size() * BYTES_PER_POINT;
    
    return blinded_set;
}

void Client::unblindElements(const std::vector<ECPoint>& server_responses) {
    auto start = high_resolution_clock::now();
    
    unblinded_set.clear();
    unblinded_set.reserve(server_responses.size());
    for (size_t i = 0; i < server_responses.size(); ++i) {
        uint64 r_inv = Crypto::modInverse(r_values[i], Crypto::N);
        unblinded_set.push_back(Crypto::pointMultiply(server_responses[i], r_inv));
    }
    
    auto end = high_resolution_clock::now();
    time_unblinding_ms = duration<double, std::milli>(end - start).count();
}

size_t Client::computeIntersection(const std::vector<ECPoint>& server_set_processed) {
    std::vector<ECPoint> sorted_server = server_set_processed;
    std::sort(sorted_server.begin(), sorted_server.end());
    
    size_t intersection_size = 0;
    for (const auto& pt : unblinded_set) {
        if (std::binary_search(sorted_server.begin(), sorted_server.end(), pt)) {
            intersection_size++;
        }
    }
    return intersection_size;
}

Server::Server(const std::vector<std::string>& dataset) 
    : raw_set(dataset), time_oprf_ms(0), time_ownset_ms(0), bytes_sent(0) {
    secret_key = Crypto::randomScalar();
}

std::vector<ECPoint> Server::evaluateOPRF(const std::vector<ECPoint>& client_blinded) {
    auto start = high_resolution_clock::now();
    
    std::vector<ECPoint> responses;
    responses.reserve(client_blinded.size());
    for (const auto& pt : client_blinded) {
        responses.push_back(Crypto::pointMultiply(pt, secret_key));
    }
    
    auto end = high_resolution_clock::now();
    time_oprf_ms = duration<double, std::milli>(end - start).count();
    
    // Simulate bytes sent to client (responses)
    bytes_sent += responses.size() * BYTES_PER_POINT;
    
    return responses;
}

std::vector<ECPoint> Server::processOwnSet() {
    auto start = high_resolution_clock::now();
    
    std::vector<ECPoint> processed;
    processed.reserve(raw_set.size());
    for (const auto& item : raw_set) {
        ECPoint Hy = Crypto::hashToCurve(item);
        processed.push_back(Crypto::pointMultiply(Hy, secret_key));
    }
    
    auto end = high_resolution_clock::now();
    time_ownset_ms = duration<double, std::milli>(end - start).count();
    
    // Server also sends these processed elements to client
    bytes_sent += processed.size() * BYTES_PER_POINT;
    
    return processed;
}
