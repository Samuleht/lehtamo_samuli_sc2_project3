#pragma once

#include <vector>
#include "body.h"

void parse_input(
    const std::string& filename,
    double& T,
    double& dt,
    int& steps,
    int& N,
    int& log_interval,
    int& save_interval,
    std::vector<Body>& bodies
);