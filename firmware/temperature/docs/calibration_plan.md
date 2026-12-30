# Planned lab procedure for temperature calibration

## Purpose
Compare the DS18B20 readings with a reference thermometer.
No calibration results have been collected yet.

## Before testing
1. Confirm the probe mounting position with the supervisor.
2. Record the reference thermometer model, resolution and accuracy.
3. Confirm the acceptable measurement error before judging results.
4. Verify GPIO4 wiring, supply and pull-up resistor.
5. Keep electronics dry. Do not immerse the probe unless its rating permits it.

## Measurement procedure
1. Choose at least three stable temperature conditions covering the
   expected operating range, using a supervisor-approved setup.
2. Place the probe and reference thermometer close together so they
   measure comparable temperatures.
3. Allow both readings to settle.
4. Record three paired readings for each condition.
5. Record the time, mounting method and any observed instability.
6. Calculate error = sensor reading - reference reading.
7. Calculate the average error and largest absolute error.
8. Compare results with the agreed acceptance criteria.
9. Investigate mounting or measurement problems before applying corrections.

## Microscope check
Repeat comparison at the approved external mounting point during cooling.
Record both temperatures and elapsed time after switch-off.
Do not infer safe covering from a test threshold.

## Outcome
Record whether the sensor meets the agreed criteria.
Any correction must be documented and retested.
Cooling readiness requires a separately approved cooling criterion.
