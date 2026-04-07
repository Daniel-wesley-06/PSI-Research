#include "Crypto.hpp"
#include "Protocol.hpp"
#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <chrono>
#include <cmath>
#include <random>

using namespace std::chrono;

size_t nextPowerOf2(size_t n) {
    if (n == 0) return 1;
    size_t p = 1;
    while (p < n) p <<= 1;
    return p;
}

std::vector<std::string> padDataset(const std::vector<std::string>& original, const std::string& dummy_prefix) {
    size_t n = original.size();
    size_t target_size = nextPowerOf2(n);
    std::vector<std::string> padded = original;
    padded.reserve(target_size);
    
    for (size_t i = n; i < target_size; ++i) {
        uint64 rand_val = Crypto::randomScalar();
        padded.push_back(dummy_prefix + "_" + std::to_string(rand_val) + "_" + std::to_string(i));
    }
    return padded;
}

std::vector<std::string> generateDataset(size_t size, std::string prefix) {
    std::vector<std::string> ds;
    ds.reserve(size);
    for (size_t i = 0; i < size; ++i) {
        ds.push_back(prefix + "_" + std::to_string(i));
    }
    return ds;
}

void runTask1(size_t size) {
    std::cout << "=== N = " << size << " ===" << std::endl;
    std::vector<std::string> client_data = generateDataset(size, "C");
    std::vector<std::string> server_data = generateDataset(size, "S");
    
    // Add exact 50% overlap
    for (size_t i = 0; i < size / 2; ++i) {
        client_data[i] = "overlap_" + std::to_string(i);
        server_data[i] = "overlap_" + std::to_string(i);
    }
    
    auto t_start_e2e = high_resolution_clock::now();
    
    Client client(client_data);
    Server server(server_data);
    
    // Execute sequence
    std::vector<ECPoint> blinded = client.blindElements();
    std::vector<ECPoint> oprf_responses = server.evaluateOPRF(blinded);
    client.unblindElements(oprf_responses);
    
    std::vector<ECPoint> server_set = server.processOwnSet();
    size_t intersection = client.computeIntersection(server_set);
    
    auto t_end_e2e = high_resolution_clock::now();
    double e2e_time = duration<double, std::milli>(t_end_e2e - t_start_e2e).count();
    
    std::cout << "Intersection Size: " << intersection << " (Expected: " << size/2 << ")\n";
    std::cout << "Total Elements Processed (n,m): " << size << ", " << size << "\n";
    std::cout << "Total Execution Time (End-to-end PSI runtime): " << e2e_time << " ms\n";
    std::cout << "Client Comp Time (Blinding + Unblinding): " << (client.time_blinding_ms + client.time_unblinding_ms) << " ms\n";
    std::cout << "Server Comp Time (OPRF Eval + Own Set): " << (server.time_oprf_ms + server.time_ownset_ms) << " ms\n";
    
    double total_computation = client.time_blinding_ms + client.time_unblinding_ms + server.time_oprf_ms + server.time_ownset_ms;
    std::cout << "Per-Element Cost (total comp time / " << size << "): " << total_computation / size << " ms/element\n";
    
    // Task 2: Communication Metrics
    std::cout << "Bytes sent (Client -> Server): " << client.bytes_sent << " B\n";
    std::cout << "Bytes sent (Server -> Client): " << server.bytes_sent << " B\n";
    size_t total_comm = client.bytes_sent + server.bytes_sent;
    std::cout << "Total Communication: " << total_comm << " B\n";
    std::cout << "Bytes per element: " << (double)total_comm / (size + size) << " B/element\n";

    std::cout << std::endl;
}

void runTask4(size_t size) {
    std::vector<std::string> client_data = generateDataset(size, "C");
    std::vector<std::string> server_data = generateDataset(size, "S");
    for (size_t i = 0; i < size / 2; ++i) {
        client_data[i] = "overlap_" + std::to_string(i);
        server_data[i] = "overlap_" + std::to_string(i);
    }
    // Baseline
    Client cb(client_data); Server sb(server_data);
    auto t0 = high_resolution_clock::now();
    auto bl = cb.blindElements(); auto or_ = sb.evaluateOPRF(bl);
    cb.unblindElements(or_); auto ss = sb.processOwnSet(); cb.computeIntersection(ss);
    auto t1 = high_resolution_clock::now();
    double t_base = duration<double, std::milli>(t1 - t0).count();
    size_t comm_base = cb.bytes_sent + sb.bytes_sent;

    // Padded
    auto pc = padDataset(client_data, "DummyC"); auto ps = padDataset(server_data, "DummyS");
    Client cp(pc); Server sp(ps);
    auto t2 = high_resolution_clock::now();
    auto bl2 = cp.blindElements(); auto or2 = sp.evaluateOPRF(bl2);
    cp.unblindElements(or2); auto ss2 = sp.processOwnSet(); cp.computeIntersection(ss2);
    auto t3 = high_resolution_clock::now();
    double t_pad = duration<double, std::milli>(t3 - t2).count();
    size_t comm_pad = cp.bytes_sent + sp.bytes_sent;

    // CSV row: n, n', t_base, t_pad, comm_base, comm_pad
    std::cout << size << "," << pc.size() << ","
              << std::fixed << std::setprecision(4) << t_base << "," << t_pad << ","
              << comm_base << "," << comm_pad << "\n";
}

void runTask5(size_t size) {
    size_t n_prime = nextPowerOf2(size);
    double entropy_bits = std::log2(static_cast<double>(n_prime) / 2.0);
    size_t uncertainty_range = n_prime / 2;
    double overhead_ratio = static_cast<double>(n_prime) / size;
    // CSV row: n, n', entropy, uncertainty, overhead_ratio
    std::cout << size << "," << n_prime << ","
              << std::fixed << std::setprecision(4) << entropy_bits << ","
              << uncertainty_range << "," << overhead_ratio << "\n";
}

int main(int argc, char* argv[]) {
    std::string mode = (argc > 1) ? argv[1] : "task4";
    std::vector<size_t> sizes = {100, 250, 500, 1000};

    if (mode == "task4") {
        std::cout << "n,n_prime,t_base_ms,t_pad_ms,comm_base_B,comm_pad_B\n";
        for (size_t s : sizes) runTask4(s);
    } else if (mode == "task5") {
        std::vector<size_t> sz5 = {100, 250, 500, 1000, 2000, 3000};
        std::cout << "n,n_prime,entropy_bits,uncertainty_range,overhead_ratio\n";
        for (size_t s : sz5) runTask5(s);
    }
    return 0;
}


