# Temperature Sensor Investigation

## 1. Overview

This document describes the investigation of an additional
temperature-dependent component installed in the Nely Tech
NT-G2401281A-FFSESW-NY display assembly.

The component was discovered during the investigation of
the LED backlight wiring.

Initial resistance measurements and thermal response testing
indicate that the component exhibits a positive temperature
coefficient.

The original manufacturer-specific documentation and host
controller are unavailable.

The primary objectives are:

- Identify the additional two-wire component.
- Characterize its electrical properties.
- Determine its resistance-temperature relationship.
- Investigate its original function.
- Evaluate potential temperature-dependent contrast compensation.
- Develop a suitable ESP32 measurement interface.
- Integrate temperature monitoring into the display firmware.

The display has already been successfully operated independently
of this component.

Temperature sensor integration is therefore a separate development
stage.

---

## 2. Investigation Status

| Investigation | Status |
|---|---|
| Physical component location | Confirmed |
| Separate cable pair identified | Confirmed |
| Initial resistance measurement | Completed |
| Positive temperature response | Confirmed |
| Temperature-dependent behavior | Confirmed |
| Schematic representation | Completed |
| ESP32 ADC pin selection | Provisional |
| Display operation without sensor | PASS |
| Manual LCD contrast adjustment | PASS |
| Exact sensor identification | Pending |
| Resistance-temperature characterization | Pending |
| Complete electrical isolation verification | Pending |
| Original host functionality | Unknown |
| ESP32 ADC integration | Pending |
| Temperature calibration | Pending |
| Automatic contrast compensation | Pending |

### 2.1 Current Project Configuration

| Parameter | Value |
|---|---|
| Hardware schematic | V0.0.2 |
| Diagnostic firmware | V0.0.7 |
| Host controller | ESP32 DevKit V1 |
| Display controller | Toshiba T6963CFG |
| Sensor connection | Disconnected |
| Proposed ADC input | ESP32 D34 |
| Measurement circuit | Proposed |
| Contrast adjustment | Manual |
| Current prototype | Breadboard |
| Next development stage | Perfboard prototype |

---

## 3. Physical Identification

### 3.1 Component Location

The display assembly contains a second red and black cable pair
in addition to the LED backlight connection.

The cable enters the display assembly near the upper edge of
the metal display frame.

A white encapsulating material covers the component and part
of the associated wiring.

The component is located close to the LCD panel.

This physical arrangement may provide thermal coupling between
the component and the display assembly.

### 3.2 Physical Characteristics

| Parameter | Observation |
|---|---|
| Connection type | Two-wire connection |
| Wire colors | Red and black |
| Mounting position | Upper display frame |
| Encapsulation | White compound |
| Visible component marking | None |
| Electrical connection to backlight | No direct connection identified |
| Component accessibility | Limited |
| Original host connection | Unknown |

The encapsulating material has been preserved to avoid mechanical
damage and changes to the thermal characteristics.

### 3.3 Schematic Representation

The additional cable pair has been included in the custom
LCD symbol used in the EasyEDA Pro hardware schematic.

| Symbol pin | Signal | Wire color | Current connection |
|---:|---|---|---|
| 23 | TEMP_R | Red | Unconnected |
| 24 | TEMP_B | Black | Unconnected |

These pin numbers are additional schematic symbol identifiers.

They are independent of the original 20-position CN1 connector.

The wire colors are documented for identification purposes.

The required electrical polarity, if applicable, has not yet
been established.

### 3.4 Separation from Backlight Wiring

The display assembly contains two separate cable pairs.

| Cable pair | Red wire | Black wire | Function |
|---|---|---|---|
| Backlight | LED_A | LED_K | LED illumination |
| Temperature component | TEMP_R | TEMP_B | Temperature-dependent resistance |

The two cable pairs must be identified before electrical testing.

> [!WARNING]
> The temperature-dependent component must not be connected
> directly to the 5 V backlight supply.

---

## 4. Initial Discovery

The additional cable pair was initially suspected to provide
a second LED backlight connection.

This hypothesis was based on the following observations:

- Identical wire colors
- Separate two-wire connection
- Uneven display illumination
- Physical proximity to the LCD assembly

Subsequent resistance measurements indicated
temperature-dependent behavior.

The component was therefore excluded from further LED power
testing and investigated separately.

Successful display operation was later established with both
temperature sensor wires disconnected.

This confirms that the component is unnecessary for basic
controller communication, display initialization and rendering
in the current prototype.

Its original function remains unknown.

---

## 5. Electrical Characterization

### Test ID: TEMP-001

### 5.1 Objective

Determine the electrical resistance of the unidentified
component at ambient temperature.

### 5.2 Test Equipment

| Equipment | Purpose |
|---|---|
| BENNING MM 3 | Resistance measurement |
| Original sensor cable | Electrical connection |
| Recovered display assembly | Device under investigation |

### 5.3 Test Conditions

| Parameter | Configuration |
|---|---|
| Measurement mode | Resistance |
| External sensor supply | Disconnected |
| Measurement connection | Red wire to black wire |
| Component condition | Installed in original assembly |
| Ambient temperature | Not recorded |
| Reference thermometer | Not used |

### 5.4 Measurement Results

| Measurement | Result |
|---|---:|
| Initial resistance | Approximately 1.92 kΩ |
| Equivalent resistance | Approximately 1,920 Ω |

The measured resistance is consistent with several commercially
available resistive temperature sensors.

The exact component type cannot be established from a single
resistance measurement.

### 5.5 Result

**Status: PASS**

The component exhibits a measurable electrical resistance
between its two connection wires.

Further temperature-dependent testing is required.

---

## 6. Thermal Response Test

### Test ID: TEMP-002

### 6.1 Objective

Determine whether the measured resistance changes in response
to an increase in temperature.

### 6.2 Test Procedure

1. Connect the multimeter to the two sensor wires.
2. Establish the initial resistance reading.
3. Apply moderate heat through finger contact with the encapsulated component.
4. Observe the resistance during warming.
5. Record the direction of resistance change.

### 6.3 Observations

| Parameter | Observation |
|---|---|
| Initial resistance | Approximately 1.92 kΩ |
| External heating method | Finger contact |
| Resistance during warming | Increasing |
| Peak resistance | Not recorded |
| Exact sensor temperature | Not recorded |
| Cooling response | Pending verification |

### 6.4 Result

**Status: PASS**

The electrical resistance increased when the component was warmed.

This behavior is consistent with a positive temperature
coefficient sensor.

The temperature coefficient can be expressed qualitatively as:

$$
\frac{dR}{dT} > 0
$$

The magnitude of the temperature coefficient has not yet been
determined experimentally.

---

## 7. Candidate Component Identification

### 7.1 KTY81 Series

The NXP KTY81 series is considered a possible component family
based on the observed electrical behavior.

These silicon temperature sensors exhibit a positive
temperature coefficient.

The following variants are of particular interest:

- KTY81/210
- KTY81/220

Both variants have a nominal resistance of 2 kΩ at 25 °C.

### 7.2 Candidate Specifications

| Parameter | KTY81/210 | KTY81/220 |
|---|---:|---:|
| Sensor technology | Silicon PTC | Silicon PTC |
| Nominal resistance at 25 °C | 2,000 Ω | 2,000 Ω |
| Minimum resistance at 25 °C | 1,980 Ω | 1,960 Ω |
| Maximum resistance at 25 °C | 2,020 Ω | 2,040 Ω |
| Resistance tolerance at 25 °C | ±1% | ±2% |
| Typical resistance at 20 °C | 1,922 Ω | 1,922 Ω |
| Reference measurement current | 1 mA | 1 mA |
| Temperature coefficient | Positive | Positive |

The candidate specifications are taken from the NXP KTY81
series datasheet, revision 05, dated 25 April 2008.

### 7.3 Identification Confidence

| Evidence | Assessment |
|---|---|
| Approximately 1,920 Ω measured | Consistent |
| Increasing resistance during warming | Consistent |
| Two-wire construction | Consistent |
| Physical proximity to LCD panel | Consistent with temperature sensing |
| Manufacturer marking | Unavailable |
| Exact resistance at 25 °C | Unverified |
| Complete temperature characteristic | Unverified |
| Original component documentation | Unavailable |

The KTY81/210 and KTY81/220 remain candidate components.

Other PTC temperature sensors with similar electrical
characteristics cannot be excluded.

### 7.4 Identification Limitations

The nominal resistance-temperature characteristics of the
KTY81/210 and KTY81/220 are identical.

Their specified resistance tolerance ranges overlap.

Even a close match with the nominal reference curve may therefore
be insufficient to distinguish between these two variants.

A calibrated resistance-temperature characteristic can still
be established without identifying the exact manufacturer
part number.

---

## 8. Reference Resistance Characteristics

The following values represent manufacturer reference data
for the KTY81/210.

They are provided for comparison with future physical measurements.

| Temperature | Minimum resistance | Typical resistance | Maximum resistance |
|---:|---:|---:|---:|
| −20 °C | 1,338 Ω | 1,367 Ω | 1,396 Ω |
| −10 °C | 1,467 Ω | 1,495 Ω | 1,523 Ω |
| 0 °C | 1,603 Ω | 1,630 Ω | 1,656 Ω |
| 10 °C | 1,748 Ω | 1,772 Ω | 1,797 Ω |
| 20 °C | 1,901 Ω | 1,922 Ω | 1,944 Ω |
| 25 °C | 1,980 Ω | 2,000 Ω | 2,020 Ω |
| 30 °C | 2,057 Ω | 2,080 Ω | 2,102 Ω |
| 40 °C | 2,217 Ω | 2,245 Ω | 2,272 Ω |
| 50 °C | 2,383 Ω | 2,417 Ω | 2,451 Ω |
| 60 °C | 2,557 Ω | 2,597 Ω | 2,637 Ω |
| 70 °C | 2,737 Ω | 2,785 Ω | 2,832 Ω |

Source: NXP KTY81 series datasheet, Table 10.

Reference continuous sensor current: 1 mA.

### 8.1 Reference Characteristic

```mermaid
xychart-beta
    title "KTY81/210 Typical Resistance Characteristic"
    x-axis "Temperature (°C)" [-20, -10, 0, 10, 20, 30, 40, 50, 60, 70]
    y-axis "Resistance (Ohm)" 1200 --> 3000
    line [1367, 1495, 1630, 1772, 1922, 2080, 2245, 2417, 2597, 2785]
```

The graph represents the nominal manufacturer characteristic.

The actual sensor installed in the display has not yet been
characterized across this temperature range.

The reference temperature range does not establish the
permissible operating temperature range of the LCD assembly.

---

## 9. Comparison With Physical Measurements

The initial measured resistance was approximately 1,920 Ω.

The typical resistance of both candidate sensors at 20 °C
is 1,922 Ω.

### 9.1 Absolute Difference

$$
\Delta R = 1920 - 1922
$$

$$
\Delta R = -2\ \Omega
$$

### 9.2 Relative Difference

$$
\Delta R_{\%} =
\frac{1920-1922}{1922} \times 100
$$

$$
\Delta R_{\%} \approx -0.104\%
$$

The measured value is numerically close to the nominal resistance
of the candidate sensors at 20 °C.

However, the ambient temperature was not independently recorded
during the initial measurement.

The displayed measurement resolution, instrument accuracy,
measurement current and sensor temperature must also be considered.

The calculated difference cannot establish the identification
or accuracy of the recovered sensor.

---

## 10. Temperature Coefficient

The nominal KTY81/210 resistance increases from 1,922 Ω at
20 °C to 2,080 Ω at 30 °C.

The approximate average sensitivity within this interval is:

$$
\frac{\Delta R}{\Delta T} =
\frac{2080-1922}{30-20}
$$

$$
\frac{\Delta R}{\Delta T} = 15.8\ \Omega/°C
$$

The corresponding approximate relative temperature coefficient
around 25 °C is:

$$
\alpha = \frac{15.8}{2000}
$$

$$
\alpha \approx 0.0079/K
$$

This corresponds to approximately 0.79% per degree Celsius.

### 10.1 Expected Resistance Changes

Using the nominal local sensitivity:

| Temperature change | Approximate resistance change |
|---:|---:|
| 0.1 °C | 1.58 Ω |
| 0.5 °C | 7.9 Ω |
| 1 °C | 15.8 Ω |
| 2 °C | 31.6 Ω |
| 5 °C | 79 Ω |
| 10 °C | 158 Ω |

These calculations apply to the candidate sensor characteristic
near room temperature.

The actual sensitivity of the recovered component remains
to be measured.

---

## 11. Possible Original Function

### 11.1 LCD Temperature Compensation

The physical placement of the component suggests that it may
have been used to monitor the temperature of the LCD assembly.

The optical characteristics of liquid crystal displays are
temperature-dependent.

Changes in temperature may influence:

- Required LCD operating voltage
- Display contrast
- Liquid crystal response time
- Viewing characteristics
- Pixel switching behavior

The original host system may have used the temperature
measurement to adjust the external contrast control signal.

### 11.2 Relationship to the Reconstructed Contrast Circuit

The hardware investigation identified the following contrast
control connections:

| Connection | Function |
|---|---|
| CN1 pin 4 | V0 contrast input |
| CN1 pin 20 | VEE negative voltage output |
| PR1 | 100 kΩ contrast trimmer |
| R2 | 10 kΩ fixed resistor |

The display became readable after establishing a sufficiently
negative contrast voltage.

| Parameter | Recorded value |
|---|---:|
| Internal negative supply | Approximately −14.2 V |
| First faint visible output | Approximately −11.1 V |
| Readable display | Approximately −12.4 V |

The measurements were obtained during separate operating
conditions.

The sensor temperature during these measurements was not
recorded.

The established V0 operating point therefore provides an
initial reference for future temperature-dependent testing.

It does not establish a temperature compensation curve.

### 11.3 Possible Original Control Architecture

```mermaid
flowchart TD
    TEMP["LCD assembly temperature"]
    SENSOR["Temperature-dependent resistor"]
    HOST["Original host controller"]
    CONTROL["External analog control circuit"]
    INPUT["CN1 Pin 4 V0"]
    BIAS["LCD bias circuitry"]
    LCD["LCD panel"]

    TEMP --> SENSOR
    SENSOR --> HOST
    HOST --> CONTROL
    CONTROL --> INPUT
    INPUT --> BIAS
    BIAS --> LCD
```

This diagram represents a possible original implementation.

The original host controller is unavailable, and no direct
evidence of its firmware or compensation algorithm has been
obtained.

### 11.4 Alternative Functions

Other possible applications include:

- General equipment temperature monitoring
- Display overheating detection
- Environmental temperature measurement
- Backlight temperature monitoring
- Temperature-dependent system initialization
- Protection against operation outside the intended temperature range

The original function remains unconfirmed.

---

## 12. Proposed ESP32 Measurement Interface

The resistive component can potentially be evaluated using
a voltage divider and an ESP32 analog-to-digital converter.

A 3.3 V measurement circuit is proposed for initial evaluation.

### 12.1 Proposed Components

| Component | Proposed value |
|---|---|
| Supply voltage | ESP32 3.3 V |
| Reference resistor | 2.2 kΩ |
| Preferred resistor tolerance | 1% or better |
| Sensor | Approximately 2 kΩ |
| ESP32 board pin | D34 |
| GPIO | 34 |
| ADC unit | ADC1 |
| ADC channel | ADC1_CH6 |
| Optional filter capacitor | 100 nF |

GPIO 34 is an input-only ADC1-capable pin on the selected ESP32
platform.

Using ADC1 avoids the ADC2 resource conflict associated with
Wi-Fi operation on the original ESP32.

The final interface remains subject to verification.

### 12.2 Proposed Circuit

```mermaid
flowchart TD
    VCC["ESP32 3V3"]
    REF["Reference resistor 2.2 kΩ"]
    NODE["Measurement node"]
    SENSOR["Temperature-dependent component"]
    ADC["ESP32 D34 / ADC1_CH6"]
    CAP["Optional 100 nF capacitor"]
    GND["ESP32 GND"]

    VCC --- REF
    REF --- NODE
    NODE --- SENSOR
    SENSOR --- GND
    NODE --- ADC
    NODE --- CAP
    CAP --- GND
```

The sensor is connected between the measurement node and ground.

Increasing sensor resistance results in an increasing
measurement voltage.

Before connecting the circuit, electrical isolation from
the LCD bias supply, logic ground, frame ground and backlight
supply must be verified.

The sensor polarity must also be investigated.

### 12.3 Voltage Divider Calculation

The measurement voltage can be calculated using:

$$
V_{ADC} =
V_{SUPPLY}
\times
\frac{R_{SENSOR}}{R_{REF}+R_{SENSOR}}
$$

Using the initial measured resistance:

$$
V_{ADC} =
3.3
\times
\frac{1920}{2200+1920}
$$

$$
V_{ADC} \approx 1.538V
$$

### 12.4 Expected Measurement Voltages

The following values are calculated using a 3.3 V supply,
a nominal 2.2 kΩ reference resistor and the typical KTY81/210
resistance characteristic.

| Temperature | Sensor resistance | Expected ADC voltage |
|---:|---:|---:|
| −20 °C | 1,367 Ω | 1.265 V |
| −10 °C | 1,495 Ω | 1.335 V |
| 0 °C | 1,630 Ω | 1.404 V |
| 10 °C | 1,772 Ω | 1.472 V |
| 20 °C | 1,922 Ω | 1.539 V |
| 25 °C | 2,000 Ω | 1.571 V |
| 30 °C | 2,080 Ω | 1.604 V |
| 40 °C | 2,245 Ω | 1.667 V |
| 50 °C | 2,417 Ω | 1.728 V |
| 60 °C | 2,597 Ω | 1.787 V |
| 70 °C | 2,785 Ω | 1.844 V |

All values are theoretical and require experimental verification.

### 12.5 Expected Voltage Sensitivity

Between 20 °C and 30 °C, the expected measurement voltage
changes from approximately 1.539 V to 1.604 V.

$$
\Delta V = 1.604V - 1.539V
$$

$$
\Delta V = 0.065V
$$

The approximate average voltage sensitivity is:

$$
\frac{\Delta V}{\Delta T} =
\frac{65mV}{10°C}
$$

$$
\frac{\Delta V}{\Delta T} \approx 6.5mV/°C
$$

| Temperature change | Expected voltage change |
|---:|---:|
| 0.1 °C | 0.65 mV |
| 0.5 °C | 3.25 mV |
| 1 °C | 6.5 mV |
| 2 °C | 13 mV |
| 5 °C | 32.5 mV |
| 10 °C | 65 mV |

These values illustrate the measurement resolution required
for temperature monitoring.

The achievable temperature accuracy depends on ADC calibration,
noise, component tolerances and the actual sensor characteristic.

### 12.6 Sensor Current

At a nominal sensor resistance of 2 kΩ:

$$
I_{SENSOR} =
\frac{3.3}{2200+2000}
$$

$$
I_{SENSOR} \approx 0.786mA
$$

### 12.7 Sensor Power Dissipation

$$
P_{SENSOR} = I_{SENSOR}^2 \times R_{SENSOR}
$$

$$
P_{SENSOR} \approx 1.23mW
$$

The potential influence of sensor self-heating must be evaluated
during calibration.

If necessary, the measurement circuit may be switched on only
during sampling or redesigned for a lower measurement current.

---

## 13. Resistance Calculation in Firmware

The sensor resistance can be calculated from the measured
divider voltage.

$$
R_{SENSOR} =
R_{REF}
\times
\frac{V_{ADC}}{V_{SUPPLY}-V_{ADC}}
$$

### 13.1 Example Implementation

```cpp
#include <Arduino.h>
#include <cmath>

float calculateSensorResistance(
    float adcVoltage,
    float supplyVoltage,
    float referenceResistance
) {
    if (!std::isfinite(adcVoltage) ||
        !std::isfinite(supplyVoltage) ||
        !std::isfinite(referenceResistance) ||
        supplyVoltage <= 0.0f ||
        referenceResistance <= 0.0f ||
        adcVoltage <= 0.0f ||
        adcVoltage >= supplyVoltage) {
        return NAN;
    }

    return referenceResistance *
           adcVoltage /
           (supplyVoltage - adcVoltage);
}
```

The implementation requires an accurate measurement of the
actual supply voltage and reference resistance.

The ADC voltage must be calibrated before the result is used
for temperature estimation.

The example is provided for future development.

It is not part of diagnostic firmware V0.0.7.

### 13.2 ADC Measurement Requirements

Future firmware should account for:

- ADC attenuation configuration
- ADC calibration
- Actual supply voltage
- Reference resistor tolerance
- Electrical noise
- ADC nonlinearity
- Multiple-sample averaging
- Sensor self-heating
- Measurement settling time

The selected ADC configuration must cover the complete
expected sensor voltage range.

---

## 14. Temperature Calculation

### 14.1 Linear Approximation

For preliminary measurements near room temperature, a local
linear approximation may be used.

Assuming the nominal KTY81/210 characteristic:

$$
T \approx 25 +
\frac{R_{SENSOR}-2000}{15.8}
$$

For a resistance of 1,920 Ω:

$$
T \approx 25 +
\frac{1920-2000}{15.8}
$$

$$
T \approx 19.94°C
$$

This result is an estimate based on the candidate sensor model
with slight extrapolation below the 20 °C reference point.

It does not establish the actual temperature of the original
measurement.

### 14.2 Example Implementation

```cpp
#include <Arduino.h>
#include <cmath>

float estimateTemperature(float resistance) {
    if (!std::isfinite(resistance) ||
        resistance < 1922.0f ||
        resistance > 2080.0f) {
        return NAN;
    }

    return 25.0f +
           (resistance - 2000.0f) / 15.8f;
}
```

This example deliberately restricts the approximation to the
20–30 °C reference interval.

The original measured resistance of approximately 1,920 Ω falls
slightly outside this example interval.

A lookup table or calibrated polynomial conversion is preferred
for a wider operating range.

### 14.3 Future Firmware Requirements

The final implementation should support:

- Calibrated ADC readings
- Multiple-sample averaging
- Supply voltage compensation
- Resistance calculation
- Temperature lookup tables
- Linear interpolation
- Sensor disconnection detection
- Short-circuit detection
- Measurement plausibility checks
- Configurable calibration offsets
- Optional self-heating reduction
- Serial diagnostic output

---

## 15. Planned Sensor Calibration

### Test ID: TEMP-003

### 15.1 Objective

Establish the actual resistance-temperature characteristic
of the recovered component.

### 15.2 Required Equipment

- BENNING MM 3 or equivalent resistance measurement instrument
- Independent reference thermometer
- Controlled temperature environment
- Original display assembly
- Measurement log

### 15.3 Proposed Measurement Points

| Target temperature | Reference resistance | Measured resistance | Deviation |
|---:|---:|---:|---:|
| 10 °C | 1,772 Ω | Pending | Pending |
| 15 °C | 1,847 Ω | Pending | Pending |
| 20 °C | 1,922 Ω | Pending | Pending |
| 25 °C | 2,000 Ω | Pending | Pending |
| 30 °C | 2,080 Ω | Pending | Pending |
| 35 °C | 2,162.5 Ω | Pending | Pending |
| 40 °C | 2,245 Ω | Pending | Pending |

The reference values at 15 °C and 35 °C are obtained through
linear interpolation between adjacent datasheet values.

The selected temperatures are intended for initial characterization
under controlled and non-condensing conditions.

### 15.4 Proposed Measurement Procedure

1. Disconnect the display and sensor from external power.
2. Position an independent temperature reference near the sensor.
3. Allow the complete assembly to reach thermal equilibrium.
4. Record the reference temperature.
5. Measure and record the sensor resistance.
6. Repeat the measurement at least three times.
7. Increase or decrease the ambient temperature gradually.
8. Repeat measurements during both heating and cooling.
9. Compare the results with the candidate sensor characteristics.

Temperature changes must remain within the verified environmental
limits of the display assembly.

Direct application of high-temperature air, open flames or
immersion of the display assembly must be avoided.

### 15.5 Calibration Objectives

- Determine the actual resistance at 25 °C.
- Determine the temperature coefficient.
- Evaluate measurement repeatability.
- Evaluate thermal hysteresis.
- Estimate thermal response time.
- Compare the measured characteristic with available reference curves.
- Determine the suitability of the proposed ESP32 measurement interface.

---

## 16. ESP32 Hardware Integration

### Test ID: TEMP-004

### 16.1 Objective

Verify the proposed voltage divider and ADC measurement
interface using the ESP32 DevKit V1.

### 16.2 Proposed Hardware Assignment

| Parameter | Assignment |
|---|---|
| ESP32 board pin | D34 |
| GPIO | 34 |
| ADC | ADC1_CH6 |
| Supply | ESP32 3V3 |
| Reference resistor | 2.2 kΩ |
| Optional filter capacitor | 100 nF |
| Sensor reference | TEMP_R / TEMP_B |
| Temperature sensor connection | Pending |

### 16.3 Preliminary Verification

Before connecting the recovered component:

- [ ] Verify electrical isolation from LCD GND.
- [ ] Verify electrical isolation from frame ground.
- [ ] Verify electrical isolation from VDD.
- [ ] Verify electrical isolation from VEE.
- [ ] Verify electrical isolation from LED_A and LED_K.
- [ ] Investigate sensor polarity.
- [ ] Measure the actual reference resistance.
- [ ] Measure the actual ESP32 3.3 V supply.
- [ ] Verify ADC operation using known resistors.

### 16.4 Reference Resistor Substitution Test

Known resistors may be used to verify the measurement
interface before connecting the recovered sensor.

The following results assume a 3.3 V supply and a 2.2 kΩ
reference resistor.

| Substitute resistance | Expected ADC voltage |
|---:|---:|
| 1 kΩ | 1.031 V |
| 2 kΩ | 1.571 V |
| 2.2 kΩ | 1.650 V |
| 5 kΩ | 2.292 V |
| 10 kΩ | 2.705 V |

These values allow the voltage divider and resistance
calculation to be evaluated independently of the sensor.

The selected ADC attenuation must support the applied
measurement voltage.

### 16.5 Proposed Diagnostic Commands

The following commands are proposed for a future firmware revision.

| Command | Proposed function |
|---|---|
| `temp` | Display estimated temperature |
| `tempraw` | Display raw ADC measurement |
| `tempvolt` | Display calibrated ADC voltage |
| `tempres` | Display calculated resistance |
| `tempmon` | Continuous temperature monitoring |
| `tempstop` | Stop temperature monitoring |

These commands are not implemented in firmware V0.0.7.

### 16.6 Perfboard Integration

The current hardware development includes a soldered
perfboard prototype.

| Parameter | Value |
|---|---|
| PCB document | 02-Perfboard-Prototype |
| Board dimensions | 90 × 70 mm |
| Grid pitch | 2.54 mm |
| Main grid positions | 806 |

The following provisions should be considered during layout:

- Accessible ESP32 D34 connection
- Two-pin sensor connector
- Reference resistor footprint
- Optional filter capacitor footprint
- Accessible ADC measurement point
- Short analog signal connections
- Separation from backlight current paths
- Separation from switching display signals

The measurement circuit remains optional until the electrical
characterization has been completed.

---

## 17. Future Automatic Contrast Compensation

### 17.1 Development Background

The successful display prototype currently uses a manually
adjustable 100 kΩ trimmer and a 10 kΩ fixed resistor.

A readable display was obtained at approximately −12.4 V
on CN1 pin 4.

The temperature-dependent component may provide a suitable
feedback signal for future automatic contrast compensation.

The required compensation direction and magnitude remain unknown.

### 17.2 Proposed System Architecture

```mermaid
flowchart TD
    SENSOR["Temperature sensor"]
    ADC["ESP32 ADC1"]
    FILTER["Filtering and calibration"]
    TEMP["Estimated panel temperature"]
    TABLE["Contrast compensation table"]
    MANUAL["Manual contrast offset"]
    LIMIT["Validated operating limits"]
    OUTPUT["External analog control circuit"]
    LCD["LCD contrast input V0"]

    SENSOR --> ADC
    ADC --> FILTER
    FILTER --> TEMP
    TEMP --> TABLE
    TABLE --> LIMIT
    MANUAL --> LIMIT
    LIMIT --> OUTPUT
    OUTPUT --> LCD
```

The compensation table must be established through physical
contrast measurements at different temperatures.

Additional analog hardware will be required to control the
negative LCD contrast voltage electronically.

> [!WARNING]
> The negative LCD bias voltage must never be connected
> directly to an ESP32 GPIO, ADC or DAC input.
> Electronic contrast control requires a suitable interface
> with independently enforced voltage limits.

### 17.3 Proposed Contrast Characterization

### Test ID: TEMP-005

| Panel temperature | VDD | VEE | Optimum V0 | Display quality |
|---:|---:|---:|---:|---|
| 10 °C | Pending | Pending | Pending | Pending |
| 15 °C | Pending | Pending | Pending | Pending |
| 20 °C | Pending | Pending | Pending | Pending |
| 25 °C | Pending | Pending | Pending | Pending |
| 30 °C | Pending | Pending | Pending | Pending |
| 35 °C | Pending | Pending | Pending | Pending |
| 40 °C | Pending | Pending | Pending | Pending |

The initial manually established contrast voltage of
approximately −12.4 V is retained as a historical reference.

It has not been assigned to a specific temperature.

During characterization, the actual LCD operating voltage
difference must be monitored.

$$
V_{LCD} = V_{DD} - V_0
$$

The permissible display bias range must be established before
automatic voltage adjustment is implemented.

### 17.4 Proposed Features

- Automatic contrast adjustment
- Manual contrast offset
- Configurable compensation curve
- Temperature monitoring
- Sensor fault detection
- Safe fallback settings
- Serial diagnostic output
- Optional MQTT temperature reporting
- Optional Home Assistant integration

### 17.5 Fault Handling

The future control implementation should detect:

- Disconnected temperature sensor
- Short-circuited sensor
- Implausible resistance values
- ADC saturation
- Excessive temperature changes
- Invalid calibration data
- Invalid compensation table entries

A sensor fault must not result in an uncontrolled increase
of the LCD bias voltage.

The fallback operating point must be established during
physical display validation.

---

## 18. Outstanding Investigations

### 18.1 Electrical Characterization

- [x] Identify the additional cable pair.
- [x] Measure initial resistance.
- [x] Verify increasing resistance during warming.
- [x] Document the component in the hardware schematic.
- [x] Verify basic display operation with the sensor disconnected.
- [ ] Verify resistance during cooling.
- [ ] Verify isolation from logic ground.
- [ ] Verify isolation from frame ground.
- [ ] Verify isolation from the negative supply.
- [ ] Verify isolation from the backlight supply.
- [ ] Investigate sensor polarity.
- [ ] Measure resistance at a known temperature.
- [ ] Determine the actual temperature coefficient.
- [ ] Identify the exact sensor model.

### 18.2 ESP32 Integration

- [x] Select a provisional ADC input.
- [ ] Assemble the voltage divider.
- [ ] Verify the reference resistor value.
- [ ] Verify the actual 3.3 V supply voltage.
- [ ] Configure ADC1.
- [ ] Verify ADC calibration.
- [ ] Validate the interface with known resistors.
- [ ] Implement resistance conversion.
- [ ] Implement temperature conversion.
- [ ] Evaluate measurement stability.
- [ ] Evaluate sensor self-heating.
- [ ] Integrate serial diagnostic commands.

### 18.3 Display Integration

- [x] Identify the internal negative voltage output.
- [x] Establish functional manual contrast adjustment.
- [x] Verify visible display output.
- [ ] Determine the relationship between temperature and display contrast.
- [ ] Establish a valid contrast operating range.
- [ ] Generate a compensation lookup table.
- [ ] Develop an electronic contrast control circuit.
- [ ] Implement automatic contrast adjustment.
- [ ] Implement sensor fault handling.
- [ ] Perform extended temperature-dependent testing.

---

## 19. Test Summary

| Test ID | Description | Result |
|---|---|---|
| TEMP-001 | Initial resistance measurement | PASS |
| TEMP-002 | Thermal response test | PASS |
| TEMP-003 | Resistance-temperature calibration | Pending |
| TEMP-004 | ESP32 ADC interface verification | Pending |
| TEMP-005 | Temperature-dependent contrast characterization | Pending |

---

## 20. Current Conclusions

### 20.1 Confirmed Findings

- A separate two-wire component is installed near the display frame.
- The component has a measured resistance of approximately 1.92 kΩ.
- The original measurement temperature was not recorded.
- The resistance increases when the component is warmed.
- The component exhibits a positive temperature coefficient under the tested conditions.
- No direct electrical connection to the LED backlight wiring was identified.
- The component is represented in hardware schematic V0.0.2.
- The display operates successfully with the component disconnected.
- Manual contrast adjustment has been successfully established.

### 20.2 Probable Findings

- The component is a resistive temperature sensor.
- The sensor may belong to a 2 kΩ silicon PTC family.
- The KTY81/210 and KTY81/220 are plausible candidates.
- The component may have been used for display temperature monitoring.
- The component may be suitable for temperature-dependent contrast compensation.

### 20.3 Unverified Findings

- Exact manufacturer and component model.
- Original resistance tolerance.
- Exact resistance-temperature characteristic.
- Original host measurement circuit.
- Required sensor polarity.
- Complete electrical isolation.
- Temperature-dependent contrast compensation.
- Long-term measurement accuracy.
- Thermal response time.
- Sensor self-heating characteristics.

### 20.4 Development Conclusion

The recovered temperature-dependent component provides an
opportunity to extend the functionality of the reconstructed
ESP32 display interface.

The successful operation of the LCD with the sensor disconnected
allows temperature characterization and firmware development
to proceed independently.

The next sensor-specific development stage is controlled
resistance-temperature characterization, followed by verification
of the proposed ESP32 ADC interface.

Automatic contrast compensation will be evaluated after both
the temperature measurement system and the permissible LCD
bias voltage range have been established.

---

## 21. References

- [NXP KTY81 Series Silicon Temperature Sensors](https://www.nxp.com/docs/en/data-sheet/KTY81_SER.pdf)
- [Espressif ESP32 ADC Documentation](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/api-reference/peripherals/adc/index.html)
- [Espressif Arduino ADC API](https://docs.espressif.com/projects/arduino-esp32/en/latest/api/adc.html)
- [Espressif ESP32 GPIO Documentation](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/api-reference/peripherals/gpio.html)
- [Espressif ESP32 Datasheet](https://www.espressif.com/sites/default/files/documentation/esp32_datasheet_en.pdf)

---

## 22. Related Documentation

### Hardware Investigation

- [Hardware Analysis](hardware-analysis.md)
- [Component Identification](component-identification.md)
- [Connector Pinout](pinout.md)
- [Power Supply Analysis](power-supply.md)
- [Contrast Control](contrast-control.md)
- [Backlight Analysis](backlight.md)
- [ESP32 Integration](esp32-integration.md)
- [Test Results](test-results.md)

### Hardware Schematics

- [Hardware Test Setup V0.0.2 – PDF](../hardware/schematics/ESP32-Nely-Hardware-Test-Setup-V0.0.2.pdf)
- [Hardware Test Setup V0.0.2 – PNG](../hardware/schematics/ESP32-Nely-Hardware-Test-Setup-V0.0.2.png)

### Firmware

- [PlatformIO Configuration](../firmware/Nely_ESP32/platformio.ini)
- [GPIO Definitions](../firmware/Nely_ESP32/include/pins.h)
- [Diagnostic Firmware](../firmware/Nely_ESP32/src/main.cpp)

---

**Hardware revision:** V0.0.2<br>
**Firmware revision:** V0.0.7<br>
**Investigation status:** Positive temperature coefficient verified<br>
**Sensor identification:** Pending<br>
**ESP32 integration:** Planned<br>
**Automatic contrast compensation:** Planned<br>
**Last updated:** 2027-01-01