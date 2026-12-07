// PS 42  ·  Solar tilt

#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cstring>
using namespace std;

// Physical model: for aligned azimuth, the incidence angle is tilt minus solar zenith.
double energy(double tilt, double zenith, double peak) {
    const double radians=3.141592653589793 / 180.0;
    return peak * cos((tilt - zenith) * radians);
}

// Repeatable swarm initialization and attraction coefficients.
unsigned state=17;
double uniform(void) {
    state=1664525u * state + 1013904223u;
    return (state >> 8) / 16777216.0;
}

int main(void) {
    // Input: zenith alone, or zenith, min tilt, max tilt, peak kWh, iterations.
    double zenith, low=0, high=90, peak=5;
    int iterations=40;
    char line[180], extra;
    if(!cin.getline(line, sizeof line)){
        return 1;
    }
    int count =
        sscanf(line, "%lf %lf %lf %lf %d %c", &zenith, &low, &high, &peak, &iterations, &extra);
    if(count==1 && sscanf(line, "%lf %c", &zenith, &extra)!=1){
        count=0;
    }
    if((count!=1 && count!=5) || !isfinite(zenith) || !isfinite(low) || !isfinite(high) ||
       !isfinite(peak) || zenith < 0 || zenith > 90 || low < 0 || low > high || high > 90 ||
       peak<=0 || iterations < 1 || iterations > 500){
        puts("Enter zenith or: zenith minTilt maxTilt peakKWh iterations");
        return 1;
    }

    // Place particles across the allowed interval, including its endpoints.
    enum { particles=20 };
    double tilt[particles], velocity[particles], personal[particles], best=low;
    for(int p=0;p < particles;p++){
        tilt[p]=low + (high - low) * p / (particles - 1);
        velocity[p]=(uniform() - .5) * (high - low) * .1;
        personal[p]=tilt[p];
        if(energy(tilt[p], zenith, peak) > energy(best, zenith, peak)){
            best=tilt[p];
        }
    }
    printf("Initial best: %.2f degrees | %.4f kWh\n", best, energy(best, zenith, peak));

    // Move toward personal and swarm bests; clamp panel tilt to its mechanical limits.
    for(int t=0;t < iterations;t++){
        for(int p=0;p < particles;p++){
            velocity[p]=.65 * velocity[p] + 1.5 * uniform() * (personal[p] - tilt[p]) +
                          1.5 * uniform() * (best - tilt[p]);
            tilt[p]=fmax(low, fmin(high, tilt[p] + velocity[p]));
            if(energy(tilt[p], zenith, peak) > energy(personal[p], zenith, peak)){
                personal[p]=tilt[p];
            }
            if(energy(personal[p], zenith, peak) > energy(best, zenith, peak)){
                best=personal[p];
            }
        }
    }
    printf("Optimized tilt: %.2f degrees | %.4f kWh\n", best, energy(best, zenith, peak));
    return 0;
}
