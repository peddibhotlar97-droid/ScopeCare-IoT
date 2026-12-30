# Planned lab procedure for energy measurements

## Current status
This is a measurement template. No current or battery-life results
have been measured yet.

## Before measuring
1. Confirm the battery, connector polarity and charging compatibility.
2. Record the actual battery model and rated capacity.
3. Agree representative operating modes with the team.
4. Ask the supervisor to confirm the current-measurement setup.
5. Measure whole-device current at the battery input for a battery-life
   estimate. Record the supply voltage and measurement point.
6. Connect a current meter in series, never directly across the battery.

## Record measurements
1. Use energy_measurements.csv.
2. Measure the complete device in each relevant operating mode.
3. Record current, voltage, measurement method and duration.
4. Define modes so their durations do not overlap.
5. If radio transmission and an LED occur together, measure that
   combination as one mode rather than counting its time twice.
6. Do not add a separate sensing current to an idle measurement
   that already includes sensing.
7. For short radio bursts, use equipment that can capture or integrate
   the current pulse. A slowly updating multimeter may miss peaks.
8. Record repeated measurements and variation.

## Calculate average current
For one representative operating cycle:

Average current in mA =
sum of (mode current in mA × mode duration in seconds)
divided by total cycle duration in seconds.

Every moment in the cycle must belong to exactly one recorded mode.
Include sensing, LEDs, radio activity and idle time.

## Estimate battery life
Estimated runtime in hours =
usable battery capacity in mAh / average battery current in mA.

Estimated runtime in days = runtime in hours / 24.

Use a documented usable-capacity estimate.
Do not assume the nominal 2900 mAh is entirely available.
Account for battery condition, temperature and device cutoff.
When current is measured at the battery input, it already includes
the power-conversion losses present during that measurement.

## Report limitations
This calculation is an estimate based on the recorded duty cycle.
Different use patterns will change the result.
A real runtime test is needed to validate the estimate.
Do not report example currents or calculated estimates as measurements.
