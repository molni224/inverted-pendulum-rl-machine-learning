# inverted-pendulum-rl-machine-learning

A cart-pole (inverted pendulum) simulation in C++ with a reinforcement learning agent written from scratch, with no ML libraries.
The agent learns to swing the pendulum up and balance it by moving the cart left and right.
Rendering uses [SFML 3](https://www.sfml-dev.org/).

## How it works

```
Pendulum (physics) ──► Environment (reward / done) ──► Agent (policy network) ──► force on cart
        ▲                                                                              │
        └──────────────────────────────────────────────────────────────────────────────┘
```

- **Pendulum** (`pendulum.h/.cpp`): the cart and pole physics, with gravity, air drag, the cart's acceleration acting on the pole, and walls at the window edges.

- **Environment** (`environment.h/.cpp`): a Gym-style interface with `reset()` and `step(force, dt, timer)`, which returns a `StepResult` holding the state, reward and done flag.
  - Reward: `-cos(θ) - 0.001·v² - 0.0001·v_cart²`. It is +1 when the pole points straight up and -1 when it hangs down.
  - An episode ends after 500 steps.

- **State** (`P_state` in `structs.h`): 5 values, `sin θ`, `cos θ`, normalized pole velocity, normalized cart velocity and normalized cart position.

- **NeuralNetwork** (`network.h/.cpp`): a fully connected MLP with ReLU hidden layers, a linear output layer and He initialization. It caches each forward pass for backpropagation, and gradients accumulate until `apply_gradients`.

- **Agent** (`agent.h/.cpp`): a Gaussian policy trained with **REINFORCE** (policy gradient).
  - The network outputs 2 values: the mean `μ = tanh(out₀)` and the log standard deviation `log σ = tanh(out₁) - 1.25`, which keeps σ between about 0.11 and 0.78.
  - An action is sampled from `N(μ, σ)`, scaled by the base force and clamped.
  - At the end of an episode, the discounted returns are computed and normalized, and the policy gradient is applied once.

- **Trajectory** (`trajectory.h`): stores states, sampled actions, log-probabilities and rewards for one episode, and computes the discounted returns.

- **Renderer** (`renderer.h/.cpp`): the main loop. It steps the environment, records the trajectory, trains at the end of each episode and draws everything.

Default setup (`main.cpp`): network `{5, 32, 32, 2}`, base force `750`, `γ = 0.99`, learning rate `0.001`.

## Project structure

```
include/   headers (agent, environment, network, pendulum, renderer, structs, trajectory)
src/       implementations + main.cpp
bin/       compiled executable (output)
build/     CMake build directory
```

## Requirements

- A C++17 compiler (GCC/MinGW, Clang or MSVC)
- CMake ≥ 3.20
- SFML 3 (Graphics, Window, System) installed where CMake's `find_package` can find it

## Build & run

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
./bin/inverted_pendulum_rl
```

If SFML is not found, point CMake at it with `-DSFML_DIR=<path-to-SFML>/lib/cmake/SFML`.
The executable is written to `bin/`.
On Windows, the SFML DLLs must be next to the executable or on your `PATH`.

## Controls

| Key | Action |
|-----|--------|
| `R` | Reset the episode (clears the current trajectory) |
| `P` | Print the network's cached activations to the console and close the window (debugging) |
| Close the window | Quit |

Training runs automatically: each time an episode ends, the agent updates its policy and the environment resets.

## Roadmap

- [ ] Fix backpropagation through the hidden layers (ReLU derivative, gradient propagation, accumulating bias gradients)
- [ ] Use `cos θ` for the cart's effect on the pole
- [ ] Fixed simulation timestep
- [ ] Log the return of each episode
- [ ] Gradient clipping and the Adam optimizer
- [ ] Headless (no-render) training mode for faster learning
- [ ] Critic network (actor-critic / A2C)
- [ ] Save and load trained weights
- [ ] Deterministic evaluation mode
