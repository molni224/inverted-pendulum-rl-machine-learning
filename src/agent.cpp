#include "agent.h"

Agent::Agent(NeuralNetwork& network): actor(network) {}

ActionResult Agent::get_action(const P_state& state, float base_force)
{
    std::vector<float> output = actor.forwardpass(state);

    //tanh on output one of network for force coefficient, median and standard distribution for noraml distribution
    //(float)tanh(output[1])-1.25f caps std dist to 0.11-0.78 so exploration is less random
    float force_coef = (float)tanh(output[0]);
    float median = force_coef;
    this->log_std = (float)tanh(output[1])-log_std_constant;
    float sigma = (float)exp(log_std);

    // exploration
    std::normal_distribution<float> dist(median,sigma);
    float sample = dist(gen);
    float sample_force = sample * base_force;
    float force = std::clamp(sample_force, -base_force, base_force);

    float z = (sample - median) / sigma;
    float log_prob = -0.5f * z * z - log_std - LOG_SQRT_2PI;

    return {force, sample, log_prob, z};
}

void Agent::train_on_episode(Trajectory traj, float gamma_discount, float l_rate)
{
    std::vector<float> future_return = traj.compute_returns(gamma_discount);
    Trajectory::normalize(future_return);

    for (size_t t = 0; t < traj.size(); ++t)
    {
        actor.forwardpass_cached(traj.states[t]);   // cache must match step t
        std::vector<float> output_grad =
            get_output_gradient(AgentType::ACTOR, traj.raw_samples[t], future_return[t]);
        actor.backpass(output_grad);                // adds into weight_grad / bias_grad
    }
    actor.apply_gradients(l_rate, 1.0f / (float)traj.size());
}

std::vector<float> Agent::get_output_gradient(AgentType agent, float raw_sample_t, float discounter_future_rewards)
{
    switch (agent)
    {
    case AgentType::ACTOR:
    {
        const std::vector<float>& output = actor.get_cache().pre_activation.back();
        float mu    = std::tanh(output[0]);
        float t     = std::tanh(output[1]);
        float sigma = std::exp(-Agent::log_std_constant + t);
        float z     = (raw_sample_t - mu) / sigma;

        float d0 = -discounter_future_rewards * (z / sigma) * (1.0f - mu * mu);
        float d1 = -discounter_future_rewards * (z * z - 1.0f) * (1.0f - t * t);
        return {d0, d1};

    }
    case AgentType::CRITIC:
    {
        /* future implementation */
        throw std::logic_error("Critic not implemented yet");
    }
    }
    throw std::invalid_argument("get_output_gradient: unknown AgentType");
}