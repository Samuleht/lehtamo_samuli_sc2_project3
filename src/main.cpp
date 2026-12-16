#include "body.h"
#include "parse.h"
#include "vec3.h"
#include <stdexcept>
#include <iostream>
#include <fstream>

void accelerate(std::vector<Body>& bodies) {
    const double G = 6.67430e-11; // Gravitational constant

    
    // Update accelerations for each object
    for (auto& body : bodies) {
        body.prev_acc = body.acc; // Store previous acceleration
        body.acc = Vec3{0.0, 0.0, 0.0}; // Reset acceleration to zero
        for (const auto& other : bodies) {
            Vec3 r = other.pos - body.pos;
            double distance = r.magnitude();
            if (distance > 0) {
                Vec3 force = G * body.mass * other.mass / (distance * distance * distance) * r;
                body.acc += force / body.mass;
                }
            }
        }
}

void update_positions(std::vector<Body>& bodies, double dt) {
    for (auto& body : bodies) {
        body.pos += body.vel * dt + 0.5 * body.acc * dt * dt;
    }
}

void update_velocities(std::vector<Body>& bodies, double dt) {
    for (auto& body : bodies) {
        body.vel += (body.acc + body.prev_acc) * dt / 2.0;
    }
}

void print_objects(const std::vector<Body>& bodies) {
    for (const auto& body : bodies) {
        std::cout << " " << body.name << ": x = (" 
                  << body.pos.x << ", " << body.pos.y << ", " << body.pos.z << "), v = (" 
                  << body.vel.x << ", " << body.vel.y << ", " << body.vel.z << ")\n";
    }
    std::cout << "\n";
}

void save(const std::vector<Body>& bodies, double time, std::ofstream& file) {
    for (const auto& body : bodies) {
        file << time << "," << body.name << "," 
             << body.pos.x << "," << body.pos.y << "," << body.pos.z << "\n";
    }
}

int main() {
    int N, log_interval, save_interval, steps;
    double dt, T;
    std::vector<Body> bodies;

    // Parse input data from file
    parse_input("input.dat", T, dt, steps, N, log_interval, save_interval, bodies);

    // Calculate the missing value among of T, dt, and steps based on the other 2
    if (T <= 0) {
        T = dt * steps;
    } else if (dt <= 0) {
        dt = T / steps;
    } else {
        steps = static_cast<int>(std::round(T / dt));
    }

    // Calculate center of mass position and velocity
    Vec3 CoM_pos{0.0, 0.0, 0.0};
    Vec3 CoM_vel{0.0, 0.0, 0.0};
    double total_mass = 0.0;
    for (const auto& body : bodies) {
        CoM_pos += body.pos * body.mass;
        CoM_vel += body.vel * body.mass;
        total_mass += body.mass;
    }
    CoM_pos /= total_mass;
    CoM_vel /= total_mass;

    // Convert positions and velocities into center of mass frame
    for (auto& body : bodies) {
        body.pos -= CoM_pos;
        body.vel -= CoM_vel;
    }

    // Initial accelerations
    accelerate(bodies);

    // Open output file
    std::ofstream output_file("output.dat");

    // Print starting message
    std::cout << "Starting simulation with " << N << " bodies for " << steps << " steps.\n"
              << "Saving data to output.dat every " << save_interval << " steps.\n";
    print_objects(bodies);
    
    // Main simulation loop
    int log_counter = 0;
    int save_counter = 0;
    int saves_made = 0;
    double time = 0.0;
    for (int step = 0; step <= steps; step++) {
        // Update positions, accelerations, and velocities
        update_positions(bodies, dt);
        accelerate(bodies);
        update_velocities(bodies, dt);

        time = step * dt;

        // Logging
        if (log_counter == log_interval) {
            std::cout << "Number of objects: " << N << " | Number of writes to file: " << saves_made << "\n"
                      << "Step " << step << ", Simulation time: " << time << " s\n";
            print_objects(bodies);
            log_counter = 0;
        }

        // Saving
        if (save_counter == save_interval) {
            save(bodies, time, output_file);
            save_counter = 0;
            saves_made++;
        }
        
        log_counter++;
        save_counter++;
    }

    // Print ending message
    std::cout << "Simulation completed!!\n" 
              << "Number of objects: " << N << " | Total steps: " << steps << " | Final time: " << time << " s" << " | Number of writes to file: " << saves_made << "\n" 
              << "Final state of objects:\n";
    print_objects(bodies);
    

    return 0;
}