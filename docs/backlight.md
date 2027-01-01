# LED Backlight Investigation

> [!IMPORTANT]
> Hardware revision V0.0.2 uses the original A/K backlight
> cable with an external 10 Ω series resistor.
>
> A previous bench measurement of 0.610 V across this
> resistor indicated approximately 61 mA.
>
> CN1 pin 19 remains disconnected.
> CN1 pin 20 supplies the external contrast adjustment circuit.
>
> The continuous LED current rating and permanent driver
> design remain unverified.

---

## 1. Overview

This document describes the electrical characterization,
functional investigation and prototype integration of the
LED backlight installed in the Nely NT-G2401281A-FFSESW-NY
graphical LCD module.

The original electrical specifications of the backlight
were unavailable during the investigation.

| Parameter | Value |
|---|---|
| Manufacturer | Nely Tech |
| Display | NT-G2401281A-FFSESW-NY |
| Resolution | 240 × 128 pixels |
| Controller | Toshiba T6963CFG |
| Backlight type | White LED |
| Host controller | ESP32 DevKit V1 |
| Hardware revision | V0.0.2 |
| Firmware revision | V0.0.7 |
| Validation date | 2026-12-31 |
| Current implementation | Fixed brightness |
| Functional status | PASS |

### 1.1 Investigation Objectives

- Identify the backlight connections.
- Reconstruct the onboard current-limiting circuitry.
- Compare LED voltage and estimated current at different series resistances.
- Establish an experimental operating point.
- Investigate uneven illumination across the display surface.
- Verify alternative backlight supply connections.
- Integrate the backlight into the ESP32 prototype.
- Determine requirements for future electronic brightness control.
- Establish requirements for a dedicated PCB implementation.

---

## 2. Investigation Status

| Investigation | Status |
|---|---|
| Backlight connection identification | Confirmed |
| LED polarity | Confirmed |
| External power supply operation | Confirmed |
| Onboard resistor identification | Confirmed |
| Resistor network reconstruction | Confirmed |
| External resistor testing | Completed |
| Current estimates | Calculated |
| CN1 pin 19 supply path | Verified with external current limiting |
| CN1 pin 20 function | Identified as VEE |
| Current repeatability | Inconsistent during CN1 testing |
| Opposite-side electrical connections | Confirmed |
| ESP32 prototype integration | PASS |
| Backlight illumination | PASS |
| Illumination uniformity | Under investigation |
| Internal LED configuration | Unknown |
| Nominal operating current | Unknown |
| Maximum permissible current | Unknown |
| Permanent current limiting | Pending |
| PWM brightness control | Pending |
| Long-term stability | Pending |

---

## 3. Physical Construction

The display assembly contains a white LED backlight
integrated into the mechanical LCD structure.

Two separate red and black cable pairs were identified
during physical inspection.

### 3.1 Cable Pair A – LED Backlight

The first cable pair is soldered directly to the rear PCB.

The corresponding PCB terminals are marked `A` and `K`.

| Wire color | PCB marking | Schematic pin | Function |
|---|---|---:|---|
| Red | A | 21 | LED anode |
| Black | K | 22 | LED cathode |

The backlight was successfully operated through these
connections using an external current-limiting resistor.

Pins 21 and 22 are schematic identifiers assigned to
the separate backlight wires.

They are not physical positions on CN1.

### 3.2 Cable Pair B – Temperature-Dependent Component

The second cable pair enters the display assembly beneath
a white encapsulated area near the display frame.

Resistance measurements identified a temperature-dependent
component.

| Property | Observation |
|---|---|
| Resistance at ambient temperature | Approximately 1.92 kΩ |
| Response to warming | Increasing resistance |
| Temperature coefficient | Positive |
| Probable function | Temperature sensing |
| Schematic pin 23 | TEMP_R |
| Schematic pin 24 | TEMP_B |

No direct electrical connection between the two cable
pairs was identified.

The second cable pair was excluded from backlight
power testing.

Both temperature sensor connections remain unused
in hardware revision V0.0.2.

Additional information is available in
[Temperature Sensor Investigation](temperature-sensor.md).

---

## 4. Original Connector Configuration

The original display installation used an 18-contact
connector fitted to a 20-position PCB footprint.

CN1 pins 19 and 20 were originally unpopulated.

The LED backlight was accessible through a separate
factory-installed cable pair.

The original host-side current regulation circuitry
is unavailable.

Consequently, the original backlight supply voltage
and current cannot be established directly from the
recovered hardware.

### 4.1 Identified Connector Functions

| Connection | Function | Prototype usage |
|---|---|---|
| CN1 pin 19 | Alternative positive backlight feed | Unconnected |
| CN1 pin 20 | Negative contrast supply (VEE) | Contrast adjustment |
| External red wire | LED anode | Connected through R1 |
| External black wire | LED cathode | GND |

CN1 pin 20 was subsequently identified as an internally
generated negative voltage output.

It is unrelated to the intended backlight return path
in the tested configuration.

> [!WARNING]
> CN1 pin 20 must not be used as the LED cathode
> or connected directly to ground.
>
> Approximately −14.2 V was measured at this terminal
> under unloaded conditions.

---

## 5. Identified Backlight Components

The following designators refer to components on
the original LCD PCB.

| Reference | Component | Nominal value or function |
|---|---|---|
| R17 | SMD resistor | 15 Ω |
| R18 | SMD resistor | 15 Ω |
| J7 | Configuration jumper | Unverified |
| J8 | Configuration connection | Unverified |
| A | LED anode terminal | Positive connection |
| K | LED cathode terminal | Negative connection |
| CN1 pin 19 | Alternative positive feed | Verified |
| CN1 pin 20 | Negative voltage output | Contrast circuit |

### 5.1 Resistor Identification

Both R17 and R18 carry the SMD marking `150`.

The standard three-digit marking gives the following
resistance.

$$
R = 15 \times 10^0
$$

$$
R = 15\,\Omega
$$

Each resistor therefore has a nominal resistance of 15 Ω.

### 5.2 Physical Package Identification

The physical dimensions of both onboard resistors
were measured to identify their approximate SMD
package size.

| Parameter | R17 | R18 |
|---|---:|---:|
| Component marking | 150 | 150 |
| Nominal resistance | 15 Ω | 15 Ω |
| Measured length | ≈3.0 mm | ≈3.0 mm |
| Measured width | ≈1.6 mm | ≈1.6 mm |
| Probable SMD package | 1206 | 1206 |
| Assumed rating for calculation | 0.25 W | 0.25 W |

The measured dimensions are consistent with the standard
1206 (3216 metric) resistor package.

The exact manufacturer, resistor series, tolerance
and rated power dissipation remain unknown.

### 5.3 Estimated Power Handling Capability

Assuming a conventional power rating of 250 mW per
resistor, the parallel combination provides a theoretical
combined power rating of 500 mW.

| Parameter | Estimated value |
|---|---:|
| Individual resistor rating | 250 mW |
| Combined resistor rating | 500 mW |
| Equivalent resistance | 7.5 Ω |
| Theoretical current at full assumed dissipation | 258 mA |

$$
I = \sqrt{\frac{P}{R}}
$$

$$
I = \sqrt{\frac{0.5}{7.5}}
$$

$$
I \approx 258.2\,\mathrm{mA}
$$

This calculation assumes equal current sharing,
nominal resistance values and suitable thermal conditions.

Actual permissible continuous current depends on
component specifications, PCB layout, ambient temperature
and thermal derating requirements.

### 5.4 Possible Original Design Considerations

The use of two identical 15 Ω resistors in parallel
may serve several engineering purposes.

- Achieving an equivalent resistance of 7.5 Ω.
- Distributing power dissipation between two components.
- Reducing localized thermal loading.
- Supporting a higher backlight operating current.
- Providing onboard current limitation through CN1 pin 19.
- Supporting alternative assembly configurations.

The following table illustrates a hypothetical 5 V
supply configuration using the onboard resistor network
exclusively.

| Assumed LED forward voltage | Calculated current | Power per resistor |
|---:|---:|---:|
| 2.8 V | 293.3 mA | 322.7 mW |
| 3.0 V | 266.7 mA | 266.7 mW |
| 3.2 V | 240.0 mA | 216.0 mW |
| 3.4 V | 213.3 mA | 170.7 mW |
| 3.5 V | 200.0 mA | 150.0 mW |
| 3.6 V | 186.7 mA | 130.7 mW |

These calculations describe hypothetical electrical
operating points.

The actual LED forward voltage depends on current
and temperature.

> [!WARNING]
> The estimated resistor power rating does not establish
> the maximum permissible LED current.
>
> Direct operation from a 5 V supply through CN1 pin 19
> without additional current limitation has not been
> validated.

---

## 6. Onboard Resistor Network

### 6.1 Resistance Measurements

All resistance measurements were performed with the
display disconnected from its power supply.

| Measurement | Resistance |
|---|---:|
| R17 left terminal → A | 7.5 Ω |
| R17 right terminal → A | 0.1 Ω |
| R18 left terminal → A | 7.5 Ω |
| R18 right terminal → A | 0.1 Ω |
| CN1 pin 19 → A | 7.7 Ω |
| CN1 pin 19 → K | >200 Ω |
| CN1 pin 20 → K | >200 Ω |

The measurements are consistent with a parallel
resistor configuration.

### 6.2 Equivalent Resistance

$$
R_{EQ} = \frac{R_{17} \times R_{18}}{R_{17}+R_{18}}
$$

$$
R_{EQ} = \frac{15 \times 15}{15+15}
$$

$$
R_{EQ} = 7.5\,\Omega
$$

The calculated resistance corresponds to the
measured resistance.

The additional resistance measured at CN1 pin 19
may include PCB traces, probe contact resistance
and measurement lead resistance.

### 6.3 Reconstructed Electrical Configuration

```mermaid
flowchart TD
    CN19["CN1 Pin 19"]
    R17["R17 15 Ω"]
    R18["R18 15 Ω"]
    A["LED Anode A"]
    RED["External Red Wire"]
    LED["LED Backlight Assembly"]
    K["LED Cathode K"]
    BLACK["External Black Wire"]

    CN19 --- R17
    CN19 --- R18

    R17 --- A
    R18 --- A

    RED --- A
    A --- LED
    LED --- K
    K --- BLACK
```

The diagram represents the reconstructed electrical
relationship between the onboard resistors and the
external backlight cable.

The optional jumper configurations remain under
investigation.

### 6.4 Supply Path Comparison

| Parameter | External A/K cable | CN1 pin 19 |
|---|---|---|
| Positive connection | Red wire | CN1.19 |
| Negative connection | Black wire | Black wire |
| R17 active | No measurable drop | Yes |
| R18 active | No measurable drop | Yes |
| Onboard series resistance | Bypassed | Approximately 7.5 Ω |
| Additional external resistance during testing | Yes | Yes |
| Used in hardware V0.0.2 | Yes | No |

The two positive supply connections must be
distinguished when interpreting current measurements
and selecting external current-limiting components.

---

## 7. Verification of the Active Current Path

### Test ID: BACKLIGHT-001

### 7.1 Objective

Determine whether the onboard resistors R17 and R18
limit the current when the backlight is supplied
through the external red and black cable pair.

### 7.2 Test Configuration

| Parameter | Configuration |
|---|---|
| External supply | 5 V DC nominal |
| External series resistor | 100 Ω |
| Positive connection | External red wire |
| Negative connection | External black wire |
| CN1 pin 19 | Disconnected |
| CN1 pin 20 | Disconnected during this test |
| Measurement instrument | BENNING MM 3 |

### 7.3 Measurement Results

| Measurement | Result |
|---|---:|
| Voltage across LED terminals | 2.84 V |
| Voltage across R17 | 0 V indicated |
| Voltage across R18 | 0 V indicated |
| Calculated external supply current | 21.60 mA |

### 7.4 Expected Voltage Drop

If the entire estimated supply current had passed
through the onboard parallel resistor network,
the expected voltage drop would have been approximately
162 mV.

$$
V_R = I \times R
$$

$$
V_R = 0.0216 \times 7.5
$$

$$
V_R = 0.162\,\mathrm{V}
$$

No corresponding voltage drop was measured across
either resistor.

### 7.5 Result

The onboard 15 Ω resistors did not provide measurable
current limitation in the tested external cable
configuration.

External current limiting must be retained when
operating the backlight through this connection.

### 7.6 Alternative Backlight Supply Through CN1 Pin 19

#### Test ID: BACKLIGHT-004

#### 7.6.1 Objective

Verify whether the onboard resistor network provides
active current limitation when supplying the LED
backlight through CN1 pin 19.

#### 7.6.2 Test Configuration

| Parameter | Configuration |
|---|---|
| Power supply | ELEGOO breadboard power supply |
| Nominal supply voltage | 5 V DC |
| Measurement instrument | BENNING MM 3 |
| Positive connection | CN1 pin 19 |
| Negative connection | External black wire (K) |
| External red wire (A) | Disconnected |
| CN1 pin 20 | Disconnected during this test |
| External current limitation | Variable series resistance |
| Internal current limitation | R17 and R18 in parallel |

Additional external resistance was retained throughout
the investigation.

#### 7.6.3 Experimental Circuit

```mermaid
flowchart TD
    PSU["5 V DC Supply"]
    EXT["External Series Resistor"]
    CN19["CN1 Pin 19"]
    R17["R17 15 Ω"]
    R18["R18 15 Ω"]
    A["LED Anode A"]
    LED["LED Backlight Assembly"]
    K["LED Cathode K"]
    GND["Supply Ground"]

    PSU --> EXT
    EXT --> CN19

    CN19 --> R17
    CN19 --> R18

    R17 --> A
    R18 --> A

    A --> LED
    LED --> K
    K --> GND
```

#### 7.6.4 Initial Electrical Verification

An additional 100 Ω external series resistor was used.

| Measurement | Result |
|---|---:|
| LED forward voltage | 2.80 V |
| Voltage across onboard resistor network | 0.11 V |
| Voltage across external resistor | 1.50 V |
| Calculated current through external resistor | 15.00 mA |
| Calculated current through onboard network | 14.67 mA |

$$
I_{LED} = \frac{0.11}{7.5}
$$

$$
I_{LED} \approx 14.67\,\mathrm{mA}
$$

The two estimates differ by approximately 2.2%.

This measurement supports the reconstructed current
path through R17 and R18.

#### 7.6.5 Extended Measurement Series

| External resistance | Supply | CN1.19 | A | K | LED voltage | R17 voltage |
|---:|---:|---:|---:|---:|---:|---:|
| 100 Ω | 4.96 V | 3.03 V | 2.89 V | 0.05 V | 2.84 V | 0.13 V |
| 70 Ω | 4.95 V | 3.17 V | 3.01 V | 0.05 V | 2.96 V | 0.16 V |
| 50 Ω | 4.94 V | 3.22 V | 3.02 V | 0.10 V | 2.92 V | 0.16 V |

The LED forward voltage was calculated from the
measured anode and cathode potentials.

$$
V_{LED} = V_A - V_K
$$

Measurements were performed sequentially.

Variations in contact resistance and measurement
resolution prevent exact voltage balance across
all recorded values.

#### 7.6.6 Calculated LED Current

| External resistance | Network voltage | Calculated LED current |
|---|---:|---:|
| 100 Ω | 0.130 V | 17.33 mA |
| 70 Ω | 0.160 V | 21.33 mA |
| 50 Ω | 0.160 V | 21.33 mA |
| 50 Ω – 2 V range | 0.170 V | 22.67 mA |
| 50 Ω – repeated measurement | 0.131 V | 17.47 mA |

#### 7.6.7 Verification of Parallel Current Distribution

| Component | Nominal resistance | Voltage drop | Calculated current |
|---|---:|---:|---:|
| R17 | 15 Ω | 0.170 V | 11.33 mA |
| R18 | 15 Ω | 0.170 V | 11.33 mA |
| Combined | 7.5 Ω | 0.170 V | 22.67 mA |

Both resistors exhibited the same voltage drop.

Assuming nominal resistor values, the current is
distributed equally between the two resistors.

$$
P_R = \frac{V_R^2}{R}
$$

$$
P_R = \frac{0.170^2}{15}
$$

$$
P_R \approx 1.93\,\mathrm{mW}
$$

The combined estimated power dissipation is
approximately 3.85 mW.

#### 7.6.8 Investigation of Parasitic Resistance

Unexpected voltage drops were observed during testing.

Resistance measurements were performed with the
power supply disconnected.

| Measurement | Resistance |
|---|---:|
| Multimeter test leads | 0.1 Ω |
| Initial cathode-to-ground connection | 9.2 Ω |
| Improved cathode-to-ground connection | 3.4 Ω |
| Corrected cathode connection resistance | ≈3.3 Ω |
| CN1 pin 19 to anode A | 7.7 Ω |
| Supply to CN1 pin 19 with external 100 Ω resistor | 105 Ω |

Additional voltage measurements were performed with
five 10 Ω resistors connected in series.

| Measurement | Result |
|---|---:|
| Nominal external resistance | 50 Ω |
| Voltage at resistor chain input | 4.94 V |
| Voltage at resistor chain output | 3.60 V |
| Total resistor chain voltage drop | 1.34 V |
| Individual resistor voltage drop | ≈0.230 V |
| Estimated current | ≈23 mA |

The expected combined voltage drop across the five
individual resistors was approximately 1.15 V.

The observed difference of approximately 0.19 V
suggests additional resistance within the temporary
connections, assuming stable current during measurement.

Possible contributing factors include:

- Breadboard contact resistance
- Jumper wire connections
- Temporary laboratory cable connections
- Connector contact resistance
- Mechanical movement during measurement
- Variation between sequential measurements

The exact contribution of each individual connection
has not been established.

#### 7.6.9 Current Stability Assessment

| Measurement | Network voltage | Calculated current |
|---|---:|---:|
| Initial 2 V range | 0.170 V | 22.67 mA |
| Repeated measurement | 0.131 V | 17.47 mA |
| Difference | 0.039 V | 5.20 mA |

The observed current reduction was approximately 23%.

The temporary test setup was unsuitable for precise
and reproducible characterization of the LED
current-voltage relationship.

#### 7.6.10 Visual Observations

- Illumination across the complete display area.
- Persistent brightness differences between opposite sides.
- No significant improvement in illumination uniformity.
- No confirmed relationship between R17/R18 and uneven illumination.

#### 7.6.11 Conclusions

The investigation established the following findings.

- CN1 pin 19 provides an alternative positive backlight connection.
- R17 and R18 are active in this configuration.
- Both onboard resistors exhibit matching voltage drops.
- The equivalent onboard resistance is approximately 7.5 Ω.
- The external cathode connection provides the return path.
- CN1 pin 20 is not required for backlight operation.
- Contact resistance may have affected current measurements.

The following parameters remain unverified.

- Original supply voltage intended for CN1 pin 19.
- Suitability of direct 5 V operation through CN1 pin 19.
- Manufacturer-rated backlight current.
- Maximum continuous LED current.
- Thermal behavior at higher operating currents.

#### 7.6.12 Test Status

| Investigation | Status |
|---|---|
| Alternative supply path | Confirmed |
| Active onboard resistor network | Confirmed |
| Parallel resistor configuration | Confirmed |
| Nominal current split calculation | Completed |
| Parasitic resistance investigation | Partially completed |
| Measurement reproducibility | Insufficient |
| Direct 5 V qualification | Pending |
| Continuous operation qualification | Pending |

**Overall result — Functional verification passed.**

Electrical characterization remains incomplete.

---

## 8. Experimental Power Supply Configuration

The backlight was initially operated independently
of the LCD logic supply.

### 8.1 Electrical Connections

| Source | Destination |
|---|---|
| External +5 V | Series resistor |
| Series resistor | Red backlight wire (A) |
| Black backlight wire (K) | Supply ground |

The external resistor was changed only while the
supply was disconnected.

The backlight was initially tested with a relatively
high resistance to limit the available current.

### 8.2 Current Prototype Circuit

Hardware revision V0.0.2 uses a single external
10 Ω resistor.

| Parameter | Configuration |
|---|---|
| External supply | +5 V nominal |
| External resistor | R1 |
| Resistance | 10 Ω |
| Positive connection | LED_A |
| Negative connection | LED_K |
| CN1 pin 19 | Unconnected |
| CN1 pin 20 | Connected to contrast circuit |
| Brightness control | Fixed |

The onboard R17 and R18 network is bypassed by
the selected positive supply connection.

---

## 9. Backlight Current Characterization

### Test ID: BACKLIGHT-002

### 9.1 Objective

Characterize the LED forward voltage and approximate
operating current using different external series resistors.

### 9.2 Test Equipment

| Equipment | Purpose |
|---|---|
| ELEGOO power supply module | 5 V DC supply |
| BENNING MM 3 | DC voltage measurements |
| External resistors | Current limitation |
| Breadboard | Temporary test circuit |

### 9.3 Measurement Method

The voltage across the backlight was measured for
each recorded resistor configuration.

The voltage across the external series resistor
was initially calculated from the nominal supply voltage.

$$
V_R = V_{SUPPLY} - V_{LED}
$$

$$
I_{LED} = \frac{V_{SUPPLY}-V_{LED}}{R}
$$

The supply current was calculated rather than measured
directly with an ammeter.

### 9.4 Measurement Results

| Series resistance | Nominal supply | LED voltage | Calculated resistor voltage | Estimated current |
|---:|---:|---:|---:|---:|
| 1,000 Ω | 5.00 V | Not recorded | — | — |
| 660 Ω | 5.00 V | Not recorded | — | — |
| 330 Ω | 5.00 V | 2.66 V | 2.34 V | 7.09 mA |
| 220 Ω | 5.00 V | 2.72 V | 2.28 V | 10.36 mA |
| 100 Ω | 5.00 V | 2.84 V | 2.16 V | 21.60 mA |

### 9.5 Visual Observations

| Series resistance | Observation |
|---:|---|
| 1,000 Ω | Very low brightness |
| 660 Ω | Very low brightness |
| 330 Ω | Weak illumination |
| 220 Ω | Visible illumination |
| 100 Ω | Sufficient brightness for bench testing |

Brightness was evaluated visually.

No calibrated luminance measurement was performed.

### 9.6 Extended Backlight Current Characterization

#### Test ID: BACKLIGHT-005

#### 9.6.1 Objective

Investigate the electrical and optical behavior of
the LED backlight at increased operating currents
using the original external backlight cable.

The investigation focused on:

- Brightness at reduced external resistance.
- LED forward voltage at increased current.
- Current estimation from measured resistor voltage drops.
- Illumination uniformity.
- Establishing an experimental operating point.
- Evaluating temporary electrical connections.

#### 9.6.2 Test Configuration

| Parameter | Configuration |
|---|---|
| Power supply | ELEGOO breadboard power supply |
| Nominal supply voltage | 5 V DC |
| Measurement instrument | BENNING MM 3 |
| Positive connection | Original red backlight wire |
| Negative connection | Original black backlight wire |
| CN1 pin 19 | Disconnected |
| CN1 pin 20 | Disconnected during this test |
| External current limitation | Series-connected 10 Ω resistors |
| Onboard current limitation | Inactive |
| Test environment | Temporary breadboard assembly |

#### 9.6.3 External Resistor Configurations

| Configuration | Number of resistors | Nominal resistance |
|---|---:|---:|
| A | 5 | 50 Ω |
| B | 4 | 40 Ω |
| C | 3 | 30 Ω |
| D | 2 | 20 Ω |
| E | 1 | 10 Ω |

Every recorded test used an external series resistor.

#### 9.6.4 Improved Current Measurement Method

Earlier current calculations were based on the
nominal supply voltage and measured LED forward voltage.

The investigation of contact resistance demonstrated
that this approach can introduce significant errors.

For the extended investigation, the voltage drop
across an individual 10 Ω series resistor was
measured directly.

$$
I_{LED} = \frac{V_R}{10\,\Omega}
$$

This method reduces the influence of unmeasured
voltage drops elsewhere in the supply path.

The calculation assumes that the resistor has its
nominal resistance and carries the complete LED current.

No direct ammeter measurement was performed.

#### 9.6.5 Extended Measurement Results

| External resistance | LED forward voltage | Voltage across one 10 Ω resistor | Calculated current |
|---:|---:|---:|---:|
| 50 Ω | Not recorded | Not recorded | Unknown |
| 40 Ω | Not recorded | Not recorded | Unknown |
| 30 Ω | Not recorded | Not recorded | Unknown |
| 20 Ω | 3.38 V | 0.460 V | 46.0 mA |
| 10 Ω | 3.60 V | 0.610 V | 61.0 mA |

The backlight remained functional throughout the
recorded test configurations.

#### 9.6.6 Detailed Analysis – 20 Ω Configuration

Two external 10 Ω resistors were connected in series.

| Parameter | Value |
|---|---:|
| Nominal supply voltage | 5.00 V |
| External series resistance | 20 Ω |
| Measured LED forward voltage | 3.38 V |
| Measured voltage across one resistor | 0.460 V |
| Calculated total resistor voltage | 0.920 V |
| Calculated LED current | 46.0 mA |
| LED electrical power | 155.48 mW |
| Combined resistor dissipation | 42.32 mW |
| Dissipation per resistor | 21.16 mW |

#### 9.6.7 Detailed Analysis – 10 Ω Configuration

A single external 10 Ω resistor was connected in
series with the original backlight cable.

| Parameter | Value |
|---|---:|
| Nominal supply voltage | 5.00 V |
| External series resistance | 10 Ω |
| Measured LED forward voltage | 3.60 V |
| Measured resistor voltage drop | 0.610 V |
| Calculated LED current | 61.0 mA |

**LED current**

$$
I_{LED} = \frac{0.610}{10}
$$

$$
I_{LED} = 61.0\,\mathrm{mA}
$$

**LED electrical power**

$$
P_{LED} = 3.60 \times 0.061
$$

$$
P_{LED} = 219.60\,\mathrm{mW}
$$

**External resistor power dissipation**

$$
P_R = 0.061^2 \times 10
$$

$$
P_R = 37.21\,\mathrm{mW}
$$

**Combined calculated power**

$$
P_{LED+R} = 219.60 + 37.21
$$

$$
P_{LED+R} = 256.81\,\mathrm{mW}
$$

This value excludes power dissipation in wiring,
connectors and other parasitic resistances.

#### 9.6.8 Electrical Comparison

| Parameter | 20 Ω | 10 Ω |
|---|---:|---:|
| LED forward voltage | 3.38 V | 3.60 V |
| Estimated LED current | 46.0 mA | 61.0 mA |
| LED electrical power | 155.48 mW | 219.60 mW |
| External resistor power | 42.32 mW | 37.21 mW |
| Combined power | 197.80 mW | 256.81 mW |

| Parameter | Change |
|---|---:|
| External resistance | −50.0% |
| LED forward voltage | +6.5% |
| LED current | +32.6% |
| LED electrical power | +41.2% |

The readings alone cannot separate the effects of
the LED current-voltage curve, supply variation
and wiring losses.

#### 9.6.9 Voltage Balance and Parasitic Resistance

The recorded voltage drops do not account for
the complete nominal supply voltage.

| Parameter | 20 Ω | 10 Ω |
|---|---:|---:|
| Nominal supply voltage | 5.00 V | 5.00 V |
| LED forward voltage | 3.38 V | 3.60 V |
| External resistor voltage | 0.92 V | 0.61 V |
| Combined accounted voltage | 4.30 V | 4.21 V |
| Difference from nominal supply | 0.70 V | 0.79 V |

Assuming an actual supply voltage of exactly 5.00 V,
the remaining voltage difference would correspond
to the following additional series resistance.

$$
R_{additional} =
\frac{V_{supply}-V_{LED}-V_R}{I_{LED}}
$$

| Configuration | Estimated additional resistance |
|---|---:|
| 20 Ω | 15.22 Ω |
| 10 Ω | 12.95 Ω |

These values are estimates based on the nominal
supply voltage.

The actual supply voltage was not recorded
simultaneously with the final measurements.

Possible contributing factors include:

- Breadboard contact resistance
- Temporary cable connections
- Connector contact resistance
- Supply voltage variation under load
- Measurement uncertainty
- Resistor tolerance

The additional resistance must not be considered
a reliable or intentional current-limiting component.

> [!WARNING]
> Replacing the temporary breadboard assembly with
> soldered connections or low-resistance wiring may
> significantly increase the LED operating current.
>
> The final current-limiting circuit must be recalculated
> and verified after changing the wiring configuration.

#### 9.6.10 Optical Observations

| External resistance | Observation |
|---:|---|
| 50 Ω | Functional illumination |
| 40 Ω | Satisfactory overall brightness |
| 30 Ω | Functional illumination |
| 20 Ω | Increased overall brightness |
| 10 Ω | Improved overall brightness |

The extended tests produced the following observations.

- Increasing LED current improved overall brightness.
- One side of the display remained visibly darker.
- Uneven illumination persisted at higher operating currents.
- The complete display area remained illuminated.
- No complete loss of illumination was observed.

The brightness difference between opposite sides
could not be eliminated by increasing the total
LED current within the tested range.

#### 9.6.11 Retained Experimental Configuration

| Parameter | Configuration |
|---|---|
| Supply | Nominal 5 V DC |
| Connection | Original external backlight cable |
| External series resistor | 10 Ω |
| Recorded LED forward voltage | 3.60 V |
| Estimated LED current | 61.0 mA |
| LED electrical power | 219.60 mW |
| External resistor dissipation | 37.21 mW |
| CN1 pin 19 | Disconnected |
| CN1 pin 20 | Disconnected during BACKLIGHT-005 |
| Brightness | Satisfactory for initial testing |
| Illumination uniformity | Uneven |
| Continuous operation qualification | Pending |

Further reduction of the external series resistance
was discontinued.

#### 9.6.12 Test Conclusions

The extended investigation established that the
backlight remained functional with external series
resistance values between 50 Ω and 10 Ω.

An estimated current of approximately 61 mA was
obtained in the temporary 10 Ω configuration.

Overall brightness improved, while uneven illumination
remained present.

The following parameters remain unverified.

- Manufacturer-rated LED current.
- Maximum continuous operating current.
- Maximum permissible LED voltage.
- Long-term thermal stability.
- Internal LED current distribution.
- Operating current with permanent wiring.
- Suitability of a 10 Ω resistor in the final circuit.
- Original backlight driver specifications.

**Overall result — Functional verification passed.**

### 9.7 ESP32 Prototype Integration

#### Test ID: BACKLIGHT-006

#### 9.7.1 Objective

Document the integration of the previously tested
backlight configuration into the ESP32-controlled
LCD prototype.

#### 9.7.2 Hardware Configuration

| Parameter | Configuration |
|---|---|
| Hardware revision | V0.0.2 |
| Firmware revision | V0.0.7 |
| ESP32 supply | USB-C |
| LCD supply | External +5 V |
| Backlight supply | External +5 V |
| External resistor | R1 – 10 Ω |
| Positive connection | Original red wire |
| Negative connection | Original black wire |
| CN1 pin 19 | Unconnected |
| CN1 pin 20 | Connected to contrast circuit |
| Contrast adjustment | PR1 100 kΩ and R2 10 kΩ |
| Brightness control | Fixed |

#### 9.7.3 Integrated Power Distribution

```mermaid
flowchart TD
    PSU["External +5 V Supply"]
    LCD["LCD Logic"]
    R1["External R1 10 Ω"]
    LED["LED Backlight"]
    GND["Common Ground"]
    ESP["ESP32 DevKit V1"]
    USB["USB-C Supply"]
    VEE["CN1.20 VEE"]
    PR["Contrast Adjustment"]

    PSU --> LCD
    PSU --> R1
    R1 -->|Red wire A| LED
    LED -->|Black wire K| GND

    USB --> ESP
    ESP --- GND
    LCD --- GND
    PSU --- GND

    LCD --> VEE
    VEE --> PR
    PR -->|CN1.4 V0| LCD
    PR --- GND
```

#### 9.7.4 Functional Results

| Function | Result |
|---|---|
| External backlight operation | PASS |
| LCD controller communication | PASS |
| Display memory write/read | PASS |
| Text rendering | PASS |
| Graphics rendering | PASS |
| Manual contrast adjustment | PASS |
| Software brightness control | Not implemented |
| Continuous operation qualification | Pending |

The backlight is operated independently of the
ESP32 firmware.

The display is also readable without backlight
illumination under suitable ambient lighting.

Successful contrast adjustment was achieved independently
of the backlight supply configuration.

#### 9.7.5 Measurement Limitations

The approximately 61 mA operating point originates
from BACKLIGHT-005.

A repeated electrical characterization with the
complete ESP32 interface, initialized LCD controller
and final contrast adjustment remains pending.

#### 9.7.6 Result

**PASS — Functional prototype integration established.**

Further electrical and thermal qualification is required
before transferring the circuit to a dedicated PCB.

---

## 10. Electrical Power Calculations

### 10.1 LED Electrical Power

$$
P_{LED} = V_{LED} \times I_{LED}
$$

### 10.2 External Resistor Power Dissipation

$$
P_R = I_{LED}^2 \times R
$$

### 10.3 Calculated Power Consumption

| External resistance | LED power | Resistor power | Combined power |
|---:|---:|---:|---:|
| 330 Ω | 18.86 mW | 16.59 mW | 35.45 mW |
| 220 Ω | 28.19 mW | 23.63 mW | 51.82 mW |
| 100 Ω | 61.34 mW | 46.66 mW | 108.00 mW |
| 20 Ω | 155.48 mW | 42.32 mW | 197.80 mW |
| 10 Ω | 219.60 mW | 37.21 mW | 256.81 mW |

The first three rows use the nominal 5.00 V supply
and assume negligible wiring losses.

The last two rows use a measured voltage drop
across one nominal 10 Ω resistor.

The combined power excludes all losses outside
the LED assembly and external resistors.

Rounding reflects the calculation and does not
indicate instrument accuracy.

### 10.4 Current Experimental Operating Point

| Parameter | Bench observation |
|---|---|
| Connection | Original A/K cable |
| External resistor | 10 Ω |
| Supply | Nominal 5 V DC |
| Measured A/K voltage | 3.60 V |
| Measured resistor voltage | 0.610 V |
| Estimated current | 61 mA |
| Total supply power | Unverified |

The recorded voltage readings add up to 4.21 V.

The difference from the nominal supply is 0.79 V.

The supply voltage under load was not recorded
simultaneously at this operating point.

### 10.5 Implications for PCB Development

The use of a low-resistance PCB connection may
reduce the additional voltage losses present in
the breadboard configuration.

For an illustrative constant LED forward voltage
of 3.60 V, a 5.00 V supply and a 10 Ω series resistor:

$$
I = \frac{5.00-3.60}{10}
$$

$$
I = 140\,\mathrm{mA}
$$

This simplified calculation assumes a constant
LED forward voltage and negligible additional losses.

The actual forward voltage will change with current
and temperature.

The result illustrates why the experimentally tested
10 Ω resistor cannot automatically be transferred
to a permanent PCB design.

---

## 11. LED Forward Voltage Characteristics

| External resistance | Estimated LED current | Measured A/K voltage |
|---:|---:|---:|
| 330 Ω | 7.09 mA | 2.66 V |
| 220 Ω | 10.36 mA | 2.72 V |
| 100 Ω | 21.60 mA | 2.84 V |
| 20 Ω | 46.0 mA | 3.38 V |
| 10 Ω | 61.0 mA | 3.60 V |

Higher estimated current coincided with higher
measured A/K voltage.

The first three estimates may overstate current
because they assign the entire remaining nominal
supply voltage to the external resistor.

The last two estimates depend on the resistance
of the individual measured component.

These observations do not establish a calibrated
current-voltage curve, a maximum current or the
operating point for a direct 5 V feed through
CN1 pin 19.

---

## 12. Uneven Illumination Investigation

### Test ID: BACKLIGHT-003

### 12.1 Initial Observation

During operation with a 100 Ω external series resistor,
the display exhibited uneven illumination.

One side of the display appeared noticeably brighter
than the opposite side.

The difference was visible from both the front
and rear of the display assembly.

### 12.2 Visual Inspection

- Uneven brightness across the display surface.
- Increased light emission near one PCB edge.
- Reduced light emission near the opposite PCB edge.
- Visible illumination across the complete display area.

The LED assembly remained functional throughout
the recorded tests.

### 12.3 Electrical Measurement Points

Four accessible solder connections were identified
near the opposite edges of the PCB.

Two measurement points were located on each side.

The black backlight wire was used as the voltage reference.

| Measurement point | Voltage |
|---|---:|
| Brighter side – upper terminal | 0.0 V |
| Brighter side – lower terminal | 2.8 V |
| Dimmer side – upper terminal | 2.8 V |
| Dimmer side – lower terminal | 0.0 V |

The terminal polarity was mirrored between
the opposite sides.

### 12.4 Continuity Measurements

| Connection | Resistance |
|---|---:|
| Brighter side upper → Dimmer side lower | 0.3 Ω |
| Brighter side lower → Dimmer side upper | 0.3 Ω |

The power supply was disconnected before performing
resistance measurements.

The measured resistance confirms low-resistance
connections between corresponding opposite-side terminals.

### 12.5 Reconstructed Electrical Relationship

```mermaid
flowchart TD
    A["Positive LED Supply"]
    K["Negative LED Supply"]
    B1["Brighter Side Lower Terminal"]
    B2["Brighter Side Upper Terminal"]
    D1["Dimmer Side Upper Terminal"]
    D2["Dimmer Side Lower Terminal"]

    A --- B1
    A --- D1
    K --- B2
    K --- D2
```

The number of internal LED strings, individual LED
connections and optical construction remain unknown.

### 12.6 Interpretation

Both sides have access to approximately the same
supply potentials.

A complete interruption of either measured supply
path is therefore unlikely.

Equal terminal voltages do not establish equal current
distribution between individual LED branches.

The current through each internal LED branch has
not been measured independently.

### 12.7 Follow-up at Higher Current

During BACKLIGHT-005 the display appeared brighter
at the 10 Ω setting than at 20 Ω.

One side remained visibly darker.

No fixed-exposure comparison or calibrated luminance
measurement was available to quantify the difference.

---

## 13. Potential Causes of Uneven Illumination

### 13.1 Unequal LED Current Distribution

Parallel LED branches may exhibit different forward
voltage characteristics.

Small differences in individual LED characteristics
can result in unequal current distribution.

The internal LED topology must be established before
this hypothesis can be confirmed.

### 13.2 LED Aging

The display PCB carries a 201407A date marking.

The operating history of the recovered display is unknown.

Aging could affect:

- Luminous output
- Forward voltage
- Brightness degradation
- Optical efficiency
- Internal contact resistance

No specific aging-related failure has been confirmed.

### 13.3 Partial LED Failure

An individual LED or internal branch may have failed
while the remaining backlight continues to operate.

Electrical continuity of the external terminals
cannot exclude an internal LED failure.

### 13.4 Optical Light-Guide Characteristics

Possible contributing factors include:

- Edge-mounted LED placement
- Light-guide geometry
- Diffuser characteristics
- Reflective layer degradation
- Mechanical displacement
- Local contamination
- Unequal optical coupling

The optical assembly has not been disassembled.

### 13.5 Operation Below Nominal Current

The initial 100 Ω test gave an estimated 21.6 mA.

The subsequent 10 Ω test gave approximately 61 mA.

The brightness difference persisted at both settings.

The intended current remains unknown.

### 13.6 Current Assessment

| Potential cause | Assessment |
|---|---|
| Complete interruption of measured supply paths | Unlikely |
| Unequal current distribution | Plausible |
| LED aging | Plausible |
| Partial LED failure | Possible |
| Optical light-guide characteristics | Possible |
| Operation below nominal current | Possible |
| Original manufacturing characteristics | Unknown |

The root cause of the uneven illumination remains unresolved.

---

## 14. Experimental Operating Limits

The manufacturer-rated LED current remains unknown.

Neither the 61 mA estimate nor the hypothetical
resistor power limit establishes a safe continuous
LED current.

The following parameters remain unknown.

- Number of individual LEDs
- Number of parallel branches
- Number of series-connected LEDs
- Nominal operating current
- Maximum continuous current
- Maximum pulsed current
- Maximum junction temperature
- Original external current regulation method
- Original brightness control implementation

> [!WARNING]
> Do not connect the external backlight cable directly
> to a 5 V supply.
>
> The onboard resistor network did not provide
> measurable current limitation during the external
> cable test.
>
> Additional current characterization requires a
> controlled current source or a suitable current-limited
> laboratory power supply.

---

## 15. Proposed ESP32 Brightness Control

A future implementation may use pulse-width modulation
to provide software-controlled backlight brightness.

The backlight must be driven through an appropriate
external switching stage.

The ESP32 GPIO will provide the control signal.

### 15.1 Proposed Architecture

```mermaid
flowchart TD
    PSU["External 5 V"]
    RES["Current Limiting"]
    LED["LED Backlight"]
    MOS["Logic-Level N-Channel MOSFET"]
    GND["Common Ground"]
    ESP["ESP32 PWM Output"]
    GATE["Gate Resistor"]
    NODE["MOSFET Gate"]
    PULL["Gate Pull-Down Resistor"]

    PSU --> RES
    RES --> LED
    LED --> MOS
    MOS --> GND

    ESP --> GATE
    GATE --> NODE
    NODE --> MOS
    NODE --- PULL
    PULL --- GND
```

The proposed circuit uses low-side switching.

The LED cathode connection and any additional ground
paths must be verified before implementing this
configuration.

### 15.2 Proposed Features

- Software-controlled brightness
- Adjustable PWM duty cycle
- Automatic brightness reduction
- Display standby mode
- Backlight timeout
- Optional ambient light compensation
- Integration with the rotary encoder menu
- Power consumption monitoring

### 15.3 Implementation Requirements

- MOSFET suitable for 3.3 V gate drive.
- Defined gate potential during ESP32 startup.
- External LED current limitation.
- Common ground reference.
- Verified LED peak current.
- Suitable PWM frequency.
- Verification of switching behavior.
- Evaluation of visible flicker.

PWM brightness control does not eliminate the
requirement for LED current limitation.

The instantaneous LED current must remain within
the permissible operating range.

### 15.4 Alternative Constant-Current Driver

A dedicated constant-current LED driver may be evaluated
during PCB development.

Potential advantages include:

- Reduced sensitivity to supply voltage variations.
- Defined LED operating current.
- Reduced influence of wiring resistance.
- Improved brightness repeatability.
- Optional integrated PWM dimming.
- Improved thermal management.

Driver selection remains pending until suitable
LED operating parameters have been established.

### 15.5 Current Firmware Status

Firmware V0.0.7 does not implement electronic
backlight control.

No ESP32 GPIO is currently assigned to the backlight.

The backlight remains externally powered at
fixed brightness.

---

## 16. Planned Additional Measurements

### 16.1 Electrical Characterization

- [x] Identify the LED connection.
- [x] Verify external cable polarity.
- [x] Measure the onboard resistor network.
- [x] Verify the active current path.
- [x] Record LED forward voltage at different currents.
- [x] Calculate experimental LED current.
- [x] Verify opposite-side voltage distribution.
- [x] Verify opposite-side electrical continuity.
- [x] Verify CN1 pin 19 operation with external current limiting.
- [x] Estimate current from a measured 10 Ω resistor voltage.
- [x] Record the 20 Ω and 10 Ω A/K test results.
- [x] Integrate the backlight into hardware V0.0.2.
- [ ] Measure LED current directly.
- [ ] Record loaded supply, resistor and A/K voltages under stable conditions.
- [ ] Repeat measurements with the complete prototype operating.
- [ ] Locate voltage losses along the supply and return leads.
- [ ] Recheck current after replacing temporary connections.
- [ ] Validate permanent current limiting and thermal behavior.
- [ ] Determine the internal LED configuration.
- [ ] Establish the rated operating current.
- [ ] Evaluate temperature-dependent current variation.

### 16.2 Optical Characterization

- [x] Compare illumination visually at 20 Ω and 10 Ω.
- [x] Verify backlight operation during ESP32 development.
- [ ] Record photographs under controlled lighting conditions.
- [ ] Compare brightness distribution at verified operating currents.
- [ ] Evaluate brightness uniformity using fixed camera exposure.
- [ ] Investigate possible optical degradation.
- [ ] Determine whether individual LED branches are inactive.

### 16.3 ESP32 Integration

- [x] Establish fixed-brightness prototype operation.
- [x] Verify independence of backlight and contrast adjustment.
- [ ] Select a suitable switching transistor.
- [ ] Evaluate a constant-current LED driver.
- [ ] Design the PWM control circuit.
- [ ] Assign a suitable ESP32 GPIO.
- [ ] Verify switching behavior.
- [ ] Implement firmware brightness control.
- [ ] Measure power consumption at different brightness levels.
- [ ] Perform extended operating tests.

### 16.4 PCB Development

- [ ] Establish a reproducible LED operating point.
- [ ] Determine the required current-limiting method.
- [ ] Verify resistor power dissipation.
- [ ] Evaluate component thermal margins.
- [ ] Verify LED cathode isolation.
- [ ] Provide suitable backlight measurement points.
- [ ] Validate operation with permanent low-resistance connections.

---

## 17. Current Conclusions

### 17.1 Test Summary

| Test ID | Description | Result |
|---|---|---|
| BACKLIGHT-001 | External cable current path | Verified |
| BACKLIGHT-002 | Initial resistance and voltage series | Completed |
| BACKLIGHT-003 | Uneven illumination investigation | Partially resolved |
| BACKLIGHT-004 | Alternative CN1 pin 19 supply | Verified |
| BACKLIGHT-005 | Extended current characterization | Completed under bench conditions |
| BACKLIGHT-006 | ESP32 prototype integration | PASS |

### 17.2 Confirmed Findings

- The red backlight wire connects to the LED anode.
- The black backlight wire connects to the LED cathode.
- The onboard R17 and R18 resistors are nominally 15 Ω each.
- Both onboard resistors form a 7.5 Ω parallel network.
- CN1 pin 19 provides an alternative positive backlight feed.
- The onboard resistor network is bypassed by the external A/K cable.
- CN1 pin 20 provides the negative contrast supply.
- External current limitation is used with the A/K cable.
- An estimated 61 mA was obtained during BACKLIGHT-005.
- A 10 Ω external resistor was retained for prototype testing.
- The backlight was successfully integrated into hardware V0.0.2.
- Uneven illumination persisted during characterization.

### 17.3 Current Prototype Configuration

| Parameter | Configuration |
|---|---|
| Supply | External +5 V nominal |
| Positive connection | Red A wire |
| Negative connection | Black K wire |
| External series resistor | R1 – 10 Ω |
| CN1 pin 19 | Unconnected |
| CN1 pin 20 | Contrast supply |
| Brightness control | Fixed |
| Firmware control | None |
| Functional operation | PASS |
| Continuous operation qualification | Pending |

### 17.4 Unverified Findings

- Manufacturer-rated LED operating current.
- Maximum permissible continuous and pulsed current.
- Original backlight driver implementation.
- Intended supply voltage at CN1 pin 19.
- Optional jumper configuration.
- Internal LED topology.
- Individual LED branch currents.
- Root cause of uneven illumination.
- Current repeatability with permanent wiring.
- Suitability of the 10 Ω resistor for PCB implementation.
- Long-term thermal stability.
- Electronic brightness control.

---

## 18. Related Documentation

- [Hardware Analysis](hardware-analysis.md)
- [Component Identification](component-identification.md)
- [Connector Pinout](pinout.md)
- [Power Supply Analysis](power-supply.md)
- [Contrast Control](contrast-control.md)
- [Temperature Sensor](temperature-sensor.md)
- [ESP32 Integration](esp32-integration.md)
- [Test Results](test-results.md)

### Hardware Documentation

- [Hardware Test Setup V0.0.2 – PDF](../hardware/schematics/ESP32-Nely-Hardware-Test-Setup-V0.0.2.pdf)
- [Hardware Test Setup V0.0.2 – PNG](../hardware/schematics/ESP32-Nely-Hardware-Test-Setup-V0.0.2.png)

### Firmware

- [GPIO Definitions](../firmware/Nely_ESP32/include/pins.h)
- [Diagnostic Firmware](../firmware/Nely_ESP32/src/main.cpp)
- [PlatformIO Configuration](../firmware/Nely_ESP32/platformio.ini)

---

**Investigation status:** Functional backlight integration verified.

**Hardware revision:** V0.0.2

**Firmware revision:** V0.0.7

**Experimental series resistance:** 10 Ω

**Previously estimated operating current:** 61 mA

**Brightness control:** Fixed

**Last updated:** 2026-12-31