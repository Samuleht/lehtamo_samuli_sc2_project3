#include "parse.h"
#include <fstream>
#include <sstream>
#include <stdexcept>


void parse_input(
    const std::string& filename,
    double& T,
    double& dt,
    int& steps,
    int& N,
    int& log_interval,
    int& save_interval,
    std::vector<Body>& bodies
) {
    // Open file for reading
    std::ifstream file(filename);
        if (!file) {
        throw std::runtime_error("Could not open input file");
    }

    // Read the file line by line
    int line_count = 0;
    std::string line;
    while (std::getline(file, line)) {
        // Ignore empty lines and comments
        if (line == "" || line[0] == '#' || line[0] == ' ') {
            continue;
        }

        std::istringstream values(line);
        if (line_count == 0) {
            if (!(values >> T >> dt >> steps)) throw std::runtime_error("Parsing error in line 1");
            if (T <= 0.0 && dt <= 0.0 || T <= 0.0 && steps <= 0.0 || dt <= 0.0 && steps <= 0.0) throw std::runtime_error("Only one of T, dt or steps can be <= 0");
        } else if (line_count == 1) {
            if (!(values >> N >> log_interval >> save_interval)) throw std::runtime_error("Parsing error in line 2");
            if (N <= 0) throw std::runtime_error("N must be positive");
            if (log_interval <= 0) throw std::runtime_error("log_interval must be positive");
            if (save_interval <= 0) throw std::runtime_error("save_interval must be positive");
        } else {
            Body body;
            if (!(values >> body.name >> body.mass >> body.pos.x >> body.pos.y >> body.pos.z
                          >> body.vel.x >> body.vel.y >> body.vel.z)) {
                throw std::runtime_error("Parsing error in line " + std::to_string(line_count + 1));
            }
            if (body.mass <= 0.0) throw std::runtime_error("Mass must be positive for object " + body.name);
            bodies.push_back(body);
        }

        line_count++;
    }
    
    // Check if the number of objects read matches N
    if (bodies.size() != N) {
        throw std::runtime_error("Number of objects read does not match N");
    }
}