#ifndef AGENT_H
#define AGENT_H
#include "network.h"
#include <algorithm>
#include "structs.h"
#include "trajectory.h"
#include <iostream>

struct ActionResult
{
    float force;
    float raw_sample;
    float log_prob;
    float z;
};
enum class AgentType
{
    ACTOR,
    CRITIC,
};

class Agent
{
private:
    static constexpr float LOG_SQRT_2PI = 0.9189385332f;
    static constexpr float log_std_constant = 1.25f;
    float log_std;
    NeuralNetwork actor;
    std::mt19937 gen{std::random_device{}()};

public:
    explicit Agent(NeuralNetwork& actor);

    ActionResult get_action(const P_state& state, float base_force);
    void train_on_episode(Trajectory traj, float gamma_discount, float l_rate);
    std::vector<float> get_output_gradient(AgentType agent, float raw_sample_t, float discounter_future_rewards);
    const NeuralNetwork& get_network() const {return actor;};
    void clear_network_cache() {actor.clear_cache();}




};




#endif