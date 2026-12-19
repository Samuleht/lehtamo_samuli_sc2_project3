import numpy as np
import matplotlib.pyplot as plt
from pathlib import Path

# Read the input parameters from the input file
try:
    with open(Path(__file__).parent / "input.dat", "r") as f:
        linecount = 0
        objects = {}
        for line in f:
            if line.startswith("#") or line.strip() == "":
                continue

            if linecount == 0:
                T, dt, steps = map(float, line.split(" "))
            elif linecount == 1:
                N, m, k = map(float, line.split(" "))
            else:
                name, mass, *rest = line.split(" ")
                objects[name] = {
                    "mass": mass,
                    "pos_array": [],
                }

            linecount += 1
        if linecount < 3:
            raise ValueError("Input file must contain at least 3 lines of data.")
except:
    raise FileNotFoundError("Input file not found.")

# Create a custom datatype to read the output file using np.loadtxt
output_dtype = np.dtype([
    ("time", "f8"),
    ("name", "U20"),
    ("x", "f8"),
    ("y", "f8"),
    ("z", "f8"),
])

# Load the simulation results from the output.dat file
raw_output = np.loadtxt(Path(__file__).parent / "output.dat", delimiter=",", dtype=output_dtype)
row_counter = 0
time_array = []
for row in raw_output:
    objects[row["name"]]["pos_array"].append([row["x"], row["y"], row["z"]])
    row_counter += 1
    if row_counter == N:
        time_array.append(row["time"])
        row_counter = 0

# Define radii of the objects for Ovito visualization (units of 10^10 meters)
# These values are arbitrary and can be adjusted depending on the desired visualization
ovito_radii = {
    "Sun": 3.0,
    "Mercury": 1.0,
    "Venus": 1.5,
    "Earth": 1.6,
    "Mars": 1.2,
    "Jupiter": 2.5,
    "Saturn": 2.4,
    "Uranus": 2.4,
    "Neptune": 2.4,
}


# Now we have all the data in the objects dictionary and the time_array list
# We write the data into a .xyz file to be used for visualization in Ovito
# We convert the distance unit to 10^10 meters and time unit to days for easier to work with values
with open(Path(__file__).parent / "output.xyz", "w") as f:
    for i, time in enumerate(time_array):
        f.write(f"{int(N)}\n")
        f.write(f'Properties=species:S:1:pos:R:3:radius:R:1 Time={time / (24*60*60):.2f}\n')
        for name, data in objects.items():
            pos = np.array(data["pos_array"][i]) / 1e10  # Convert to 10^10 meters
            f.write(f"{name} {pos[0]} {pos[1]} {pos[2]} {ovito_radii.get(name, 1)}\n")