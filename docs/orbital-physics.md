# Orbital physics

[Back to README](../README.md)

The simulation applies Newtonian gravitational attraction between the Sun and each planet through `Physics::applyGravity()` in [physics.cpp](../src/physics.cpp).

## Gravity

For a planet at distance r from the Sun, the gravity calculation is:

```text
direction = (sun.position - planet.position) / r
force = G * sun.mass * planet.mass / r²
acceleration = direction * force / planet.mass
```

The normalized direction points toward the Sun. Acceleration increases as the planet approaches the Sun. Each planet is initially positioned on the positive X axis with an initial negative Y velocity that provides tangential motion.

The application uses a gravitational constant of 800 and a Sun mass of 1000 in its own simulation units. Planet sizes, masses and starting distances are selected for visual experimentation rather than astronomical-scale measurements.

## Velocity Verlet integration

The integration method updates both position and velocity using acceleration at two positions.

```text
newPosition = position + velocity * dt + 0.5 * acceleration * dt²
newAcceleration = gravity evaluated at newPosition
newVelocity = velocity + 0.5 * (acceleration + newAcceleration) * dt
```

The time step is calculated by dividing the change in SDL ticks by 10.0. This makes the simulated time go faster than the normal conversion of milliseconds to seconds.

When the initial separation is at most one unit, the code uses a velocity-only position step to reduce the risk of a singularity. The new separation after integration currently has no separate zero-distance guard.

## Experimenting

Edit the initial parameters in [main.cpp](../src/main.cpp) and rebuild. A faster tangential velocity can produce a wider orbit or an escaping trajectory. A slower velocity can bring the planet closer to the Sun.

Only the planet is accelerated in each call. The Sun remains fixed and planet-to-planet gravitational effects are outside the current implementation. Very large time steps can reduce numerical stability.