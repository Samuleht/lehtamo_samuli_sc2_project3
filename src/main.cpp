#include "body.h"
#include "vec3.h"
#include "parse.h"

int main() {
    int N, log_interval, save_interval, steps;
    double dt, T;
    std::vector<Body> bodies;

    parse_input("input.dat", T, dt, steps, N, log_interval, save_interval, bodies);


    return 0;
}