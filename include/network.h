#ifndef NETWORK_H
#define NETWORK_H
#include "structs.h"
#include <stdexcept>
#include <iostream>
#include <vector>
#include <random>
#include <cmath>

class NeuralNetwork
{
private:
    float l_rate = 0.001f;
    std::vector<int> architecture;
    std::vector<std::vector<float>> weights;
    std::vector<std::vector<float>> bias;
    std::vector<std::vector<float>> grad_w;   // same shape as weights
    std::vector<std::vector<float>> grad_b;   // same shape as bias
    ForwardsCache cache;
   
    
    void initialize_weights();
    
    
    
public:
    static float ReLU(float x);
    static float ReLu_derivative(float x) {/*nothing yet*/ return x*0.f;};
    static std::vector<float> softmax(const std::vector<float>& input);
    explicit NeuralNetwork(const std::vector<int>& architecture);
    void validate_architecture(const std::vector<int>& architecture);

    void clear_cache() {cache.clear();}
    const ForwardsCache& get_cache() const {return cache;}
    
    std::vector<float> forwardpass(const P_state& input);
    std::vector<float> forwardpass_cached(const P_state& input);
    void zero_grad();
    void apply_gradients(float lr, float scale);
    void backpass(const std::vector<float>& output_gradient);
    float loss_func();
};


#endif