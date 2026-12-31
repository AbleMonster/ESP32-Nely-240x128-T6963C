# LED Backlight Investigation

> **Bench update** — [Firmware 0.0.7 wiring and test results](bench-0.0.7.md) supersede earlier proposals and pending status entries below. CN1.20 supplies VEE. /RD uses D4. The prototype passed 16 RAM comparisons and rendered text and graphics.

> [!IMPORTANT]
> The latest bench test used the original A/K cable and a 10 Ω external resistor.
> The measured 0.610 V across that resistor implies approximately 61 mA.
> Wiring losses remain unresolved. The 10 Ω value is specific to this temporary setup.
> The continuous current rating and permanent driver design remain open.

## 1. Overview

This document describes the electrical characterization and functional investigation of the LED backlight installed in the Nely NT-G2401281A-FFSESW-NY graphical LCD module.

The original electrical specifications of the backlight were unavailable during the investigation.

The investigation has six objectives.

- Identify the backlight connections.
- Reconstruct the onboard current-limiting circuitry.
- Compare LED voltage and estimated current at different series resistances.
- Establish a suitable experimental operating point.
- Investigate uneven illumination across the display surface.
- Determine the requirements for future electronic brightness control.

## 2. Investigation Status

| Investigation | Status |
|---|---|
| Backlight connection identification | Confirmed |
| LED polarity | Confirmed |
| External power supply operation | Confirmed |
| Onboard resistor identification | Confirmed |
| Resistor network reconstruction | Confirmed |
| External resistor testing | Bench series completed |
| Current estimates | Calculated where readings were available |
| CN1 pin 19 supply path | Verified with additional series resistance |
| Current repeatability | Inconsistent in the CN1 test |
| Permanent current limiting | Pending |
| Opposite-side electrical connections | Confirmed |
| Illumination uniformity | Under investigation |
| Internal LED configuration | Unknown |
| Nominal operating current | Unknown |
| Maximum permissible current | Unknown |
| PWM brightness control | Pending |
| Long-term stability | Pending |

## 3. Physical Construction

The display assembly contains a white LED backlight integrated into the mechanical LCD structure.

Two separate red and black cable pairs were identified during physical inspection.

### 3.1 Cable Pair A – LED Backlight

The first cable pair is soldered directly to the rear PCB.

The corresponding PCB terminals are marked `A` and `K`.

| Wire color | PCB marking | Function |
|---|---|---|
| Red | A | LED anode |
| Black | K | LED cathode |

The backlight was successfully operated through these connections using an external current-limiting resistor.

### 3.2 Cable Pair B – Temperature-Dependent Component

The second cable pair enters the display assembly beneath a white encapsulated area near the display frame.

Resistance measurements identified a temperature-dependent component.

| Property | Observation |
|---|---|
| Resistance at ambient temperature | Approximately 1.92 kΩ |
| Response to warming | Increasing resistance |
| Temperature coefficient | Positive |
| Probable function | Temperature sensing |

No direct electrical connection between the two cable pairs was identified.

The second cable pair was excluded from further backlight power testing.

Additional information is available in
[Temperature Sensor Investigation](temperature-sensor.md).

## 4. Original Connector Configuration

The original display installation used an 18-contact connector fitted to a 20-position PCB footprint.

CN1 pins 19 and 20 were unpopulated.

The LED backlight was accessible through a separate cable pair.

The original host-side current regulation circuitry is unavailable.

Consequently, the original backlight supply voltage and current cannot be established directly from the recovered hardware.

## 5. Identified Backlight Components

| Reference | Component | Nominal value |
|---|---|---:|
| R17 | SMD resistor | 15 Ω |
| R18 | SMD resistor | 15 Ω |
| J7 | Configuration jumper | Unverified |
| J8 | Configuration connection | Unverified |
| A | LED anode terminal | — |
| K | LED cathode terminal | — |
| CN1 pin 19 | Alternative positive feed | Verified with external current limiting |
| CN1 pin 20 | Unused pad | Function unknown |

### 5.1 Resistor Identification

Both R17 and R18 carry the SMD marking `150`.

The standard three-digit marking gives the following resistance.

$$
R = 15 \times 10^0
$$

$$
R = 15\ \Omega
$$

Each resistor therefore has a nominal resistance of 15 Ω.

### 5.2 Physical Package Identification

The physical dimensions of both onboard resistors were measured
to identify their approximate SMD package size.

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

The exact manufacturer, resistor series, tolerance and rated
power dissipation remain unknown.

### 5.3 Estimated Power Handling Capability

Assuming a conventional power rating of 250 mW per resistor,
the parallel combination provides a theoretical combined power
rating of 500 mW.

| Parameter | Estimated value |
|---|---:|
| Individual resistor rating | 250 mW |
| Combined resistor rating | 500 mW |
| Equivalent resistance | 7.5 Ω |
| Theoretical current at full rated dissipation | 258 mA |

The theoretical current is calculated using the assumed
combined power rating.

$$
I = \sqrt{\frac{P}{R}}
$$

$$
I = \sqrt{\frac{0.5}{7.5}}
$$

$$
I \approx 258.2\ \mathrm{mA}
$$

This calculation assumes equal current sharing, nominal
resistance values and suitable thermal conditions.

Actual permissible continuous current depends on the component
specifications, PCB layout, ambient temperature and thermal
derating requirements.

### 5.4 Possible Original Design Considerations

The use of two identical 15 Ω resistors in parallel may serve
several engineering purposes.

- Achieving an equivalent resistance of 7.5 Ω.
- Distributing power dissipation between two components.
- Reducing localized thermal loading.
- Supporting a higher backlight operating current.
- Providing onboard current limitation through CN1 pin 19.
- Supporting alternative assembly configurations.

The following table illustrates a hypothetical 5 V supply
configuration using the onboard resistor network exclusively.

| Assumed LED forward voltage | Calculated current | Power per resistor |
|---:|---:|---:|
| 2.8 V | 293.3 mA | 322.7 mW |
| 3.0 V | 266.7 mA | 266.7 mW |
| 3.2 V | 240.0 mA | 216.0 mW |
| 3.4 V | 213.3 mA | 170.7 mW |
| 3.5 V | 200.0 mA | 150.0 mW |
| 3.6 V | 186.7 mA | 130.7 mW |

These calculations describe hypothetical electrical operating
points. The actual LED forward voltage depends on current and
temperature.

The resistor network may have been designed to provide complete
current limitation for a specified backlight supply voltage.

The original manufacturer specifications are required to
confirm this hypothesis.

> [!WARNING]
> The estimated resistor power rating does not establish
> the maximum permissible LED current.
>
> Direct operation from a 5 V supply through CN1 pin 19
> without additional current limitation has not been validated.

## 6. Onboard Resistor Network

### 6.1 Resistance Measurements

All resistance measurements were performed with the display disconnected from its power supply.

| Measurement | Resistance |
|---|---:|
| R17 left terminal → A | 7.5 Ω |
| R17 right terminal → A | 0.1 Ω |
| R18 left terminal → A | 7.5 Ω |
| R18 right terminal → A | 0.1 Ω |
| CN1 pin 19 → A | 7.7 Ω |
| CN1 pin 19 → K | >200 Ω |
| CN1 pin 20 → K | >200 Ω |

The measurements are consistent with a parallel resistor configuration.

### 6.2 Equivalent Resistance

The parallel resistance follows from the two nominal values.

$$
R_{EQ} = \frac{R_{17} \times R_{18}}{R_{17}+R_{18}}
$$

Substituting the nominal values gives the following result.

$$
R_{EQ} = \frac{15 \times 15}{15+15}
$$

$$
R_{EQ} = 7.5\ \Omega
$$

The calculated resistance corresponds to the measured resistance.

The additional resistance measured at CN1 pin 19 may include PCB traces, probe contact resistance and measurement lead resistance.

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

The diagram represents the reconstructed electrical relationship between the onboard resistors and the external backlight cable.

Optional jumper configurations and the complete function of CN1 pin 20 remain under investigation.

## 7. Verification of the Active Current Path

**Test ID: BACKLIGHT-001**

### 7.1 Objective

Determine whether the onboard resistors R17 and R18 limit the current when the backlight is supplied through the external red and black cable pair.

### 7.2 Test Configuration

| Parameter | Configuration |
|---|---|
| External supply | 5 V DC |
| External series resistor | 100 Ω |
| Positive connection | External red wire |
| Negative connection | External black wire |
| CN1 pin 19 | Disconnected |
| CN1 pin 20 | Disconnected |
| Measurement instrument | BENNING MM 3 |

### 7.3 Measurement Results

| Measurement | Result |
|---|---:|
| Voltage across LED terminals | 2.84 V |
| Voltage across R17 | 0 V indicated |
| Voltage across R18 | 0 V indicated |
| Calculated external supply current | 21.60 mA |

### 7.4 Expected Voltage Drop

If the entire estimated supply current had passed through the onboard parallel resistor network, the expected voltage drop would have been about 162 mV.

$$
V_R = I \times R
$$

$$
V_R = 0.0216 \times 7.5
$$

$$
V_R = 0.162\,\mathrm{V}
$$

No corresponding voltage drop was measured across either resistor.

### 7.5 Result

The onboard 15 Ω resistors do not provide measurable current limitation in the tested external cable configuration.

External current limiting must be retained when operating the backlight through this connection.

This finding applies to the investigated PCB configuration with CN1 pins 19 and 20 disconnected.

### 7.6 Alternative Backlight Supply Through CN1 Pin 19

**Test ID: BACKLIGHT-004**

#### 7.6.1 Objective

Verify whether the onboard resistor network provides active
current limitation when supplying the LED backlight through
CN1 pin 19.

The investigation also evaluates the electrical behavior of
the integrated resistor network under different external
current-limiting configurations.

#### 7.6.2 Test Configuration

| Parameter | Configuration |
|---|---|
| Power supply | ELEGOO breadboard power supply |
| Nominal supply voltage | 5 V DC |
| Measurement instrument | BENNING MM 3 |
| Positive connection | CN1 pin 19 |
| Negative connection | External black wire (K) |
| External red wire (A) | Disconnected |
| CN1 pin 20 | Disconnected |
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
    R17["R17 - 15 Ω"]
    R18["R18 - 15 Ω"]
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

The onboard parallel resistor network remains part of
the active current path in this configuration.

#### 7.6.4 Initial Electrical Verification

The initial test was performed using an additional
100 Ω external series resistor.

| Measurement | Result |
|---|---:|
| LED forward voltage | 2.80 V |
| Voltage across onboard resistor network | 0.11 V |
| Voltage across external resistor | 1.50 V |
| Calculated current through external resistor | 15.00 mA |
| Calculated current through onboard network | 14.67 mA |

The current through the onboard resistor network was
calculated using its equivalent resistance.

$$
I_{LED} = \frac{V_{R17}}{R_{EQ}}
$$

$$
I_{LED} = \frac{0.11}{7.5}
$$

$$
I_{LED} \approx 14.67\ \mathrm{mA}
$$

The estimates differ by about 2.2%.

This measurement supports the reconstructed current path
through R17 and R18.

#### 7.6.5 Extended Measurement Series

The external series resistance was progressively reduced
while retaining the onboard resistor network.

All voltages were measured using the BENNING MM 3.

| External resistance | Supply | CN1 pin 19 | A | K | LED voltage | R17 voltage |
|---:|---:|---:|---:|---:|---:|---:|
| 100 Ω | 4.96 V | 3.03 V | 2.89 V | 0.05 V | 2.84 V | 0.13 V |
| 70 Ω | 4.95 V | 3.17 V | 3.01 V | 0.05 V | 2.96 V | 0.16 V |
| 50 Ω | 4.94 V | 3.22 V | 3.02 V | 0.10 V | 2.92 V | 0.16 V |

The LED forward voltage was calculated from the measured
anode and cathode potentials.

$$
V_{LED} = V_A - V_K
$$

The measurements were performed sequentially.

Variations in contact resistance and measurement resolution
prevent exact voltage balance across all recorded values.

#### 7.6.6 Calculated LED Current

The voltage drop across the onboard resistor network was
used to calculate the approximate total LED current.

| External resistance | Network voltage | Calculated LED current |
|---:|---:|---:|
| 100 Ω | 0.130 V | 17.33 mA |
| 70 Ω | 0.160 V | 21.33 mA |
| 50 Ω | 0.160 V | 21.33 mA |
| 50 Ω – 2 V range | 0.170 V | 22.67 mA |
| 50 Ω – repeated measurement | 0.131 V | 17.47 mA |

The repeated measurements show variation
within the temporary test setup.

#### 7.6.7 Verification of Parallel Current Distribution

Both onboard resistors were measured individually using
the 2 V DC measurement range.

| Component | Nominal resistance | Voltage drop | Calculated current |
|---|---:|---:|---:|
| R17 | 15 Ω | 0.170 V | 11.33 mA |
| R18 | 15 Ω | 0.170 V | 11.33 mA |
| Combined | 7.5 Ω | 0.170 V | 22.67 mA |

Both resistors exhibited the same voltage drop.

Assuming nominal resistor values, the current is distributed
equally between the two resistors.

The calculated power dissipation per resistor is.

$$
P_R = \frac{V_R^2}{R}
$$

$$
P_R = \frac{0.170^2}{15}
$$

$$
P_R \approx 1.93\ \mathrm{mW}
$$

The combined estimated power dissipation is approximately
3.85 mW.

#### 7.6.8 Investigation of Parasitic Resistance

Unexpected voltage drops were observed during testing.

Resistance measurements were performed with the power
supply disconnected.

| Measurement | Resistance |
|---|---:|
| Multimeter test leads | 0.1 Ω |
| Initial cathode-to-ground connection | 9.2 Ω |
| Improved cathode-to-ground connection | 3.4 Ω |
| Corrected cathode connection resistance | ≈3.3 Ω |
| CN1 pin 19 to anode A | 7.7 Ω |
| Supply to CN1 pin 19 with external 100 Ω resistor | 105 Ω |

Additional voltage measurements were performed during
operation with five 10 Ω resistors connected in series.

| Measurement | Result |
|---|---:|
| Nominal external resistance | 50 Ω |
| Voltage at resistor chain input | 4.94 V |
| Voltage at resistor chain output | 3.60 V |
| Total resistor chain voltage drop | 1.34 V |
| Individual resistor voltage drop | ≈0.230 V |
| Estimated current through individual resistors | ≈23 mA |

The expected combined voltage drop across the five
individual resistors was approximately 1.15 V.

The observed difference of approximately 0.19 V suggests
additional resistance within the temporary connections,
assuming stable current during measurement.

Several factors could contribute.

- Breadboard contact resistance.
- Jumper wire connections.
- Temporary laboratory cable connections.
- Connector contact resistance.
- Mechanical movement during measurement.
- Variation between sequential measurements.

The exact contribution of each individual connection
has not been established.

#### 7.6.9 Current Stability Assessment

Repeated measurements were performed without intentionally
changing the 50 Ω external resistor configuration.

| Measurement | Network voltage | Calculated current |
|---|---:|---:|
| Initial 2 V range | 0.170 V | 22.67 mA |
| Repeated measurement | 0.131 V | 17.47 mA |
| Difference | 0.039 V | 5.20 mA |

The observed current reduction was approximately 23%.

The temporary test setup was therefore unsuitable for
precise and reproducible characterization of the LED
current-voltage relationship.

#### 7.6.10 Visual Observations

The backlight remained functional throughout the test series.

The following observations were recorded.

- Illumination across the complete display area.
- Persistent brightness differences between opposite sides.
- No significant improvement in illumination uniformity.
- No confirmed relationship between the onboard resistor
  network and the uneven illumination.

#### 7.6.11 Conclusions

The investigation established the following findings.

- CN1 pin 19 provides an alternative positive backlight
  supply connection.
- R17 and R18 are electrically active when the backlight
  is supplied through CN1 pin 19.
- Both onboard resistors exhibit matching voltage drops.
- The equivalent onboard resistance is approximately 7.5 Ω.
- The external cathode connection can provide the return path.
- CN1 pin 20 is not required for the tested configuration.
- The 50 Ω test produced inconsistent current estimates. Contact resistance may have contributed.

The following parameters remain unverified.

- Original supply voltage intended for CN1 pin 19.
- Suitability of direct 5 V operation through CN1 pin 19.
- Manufacturer-rated backlight current.
- Maximum continuous LED current.
- Thermal behavior at higher operating currents.
- Original purpose of CN1 pin 20.

> [!IMPORTANT]
> Operation through CN1 pin 19 has been experimentally
> verified with additional external current limitation.
>
> Operation using only the onboard 7.5 Ω resistor network
> has not been tested or qualified.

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

Electrical characterization remains incomplete due to
measurement variability and unavailable manufacturer
specifications.

## 8. Experimental Power Supply Configuration

The backlight was operated independently of the LCD logic supply during the initial characterization.

```mermaid
flowchart LR
    PSU["5 V DC"]
    RES["External Series Resistor"]
    A["Anode A"]
    LED["LED Backlight"]
    K["Cathode K"]

    PSU --> RES
    RES --> A
    A --> LED
    LED --> K
    K --> GND["Ground"]
```

### 8.1 Electrical Connections

| Source | Destination |
|---|---|
| External +5 V | Series resistor |
| Series resistor | Red backlight wire |
| Black backlight wire | Supply ground |

The external resistor was changed only while the supply was disconnected.

The backlight was initially tested with a relatively high resistance to limit the available current.

## 9. Backlight Current Characterization

**Test ID: BACKLIGHT-002**

### 9.1 Objective

Characterize the LED forward voltage and approximate operating current using different external series resistors.

### 9.2 Test Equipment

| Equipment | Purpose |
|---|---|
| ELEGOO power supply module | 5 V DC supply |
| BENNING MM 3 | DC voltage measurements |
| External resistors | Current limitation |
| Breadboard | Temporary test circuit |

### 9.3 Measurement Method

The voltage across the backlight was measured for each recorded resistor configuration.

The voltage across the external series resistor was calculated from the nominal supply voltage.

$$
V_R = V_{SUPPLY} - V_{LED}
$$

The resulting LED current was calculated using Ohm's law.

$$
I_{LED} = \frac{V_{SUPPLY}-V_{LED}}{R}
$$

The supply current was calculated rather than measured directly with an ammeter.

### 9.4 Measurement Results

| Series resistance | Supply voltage | LED voltage | Resistor voltage | Calculated current |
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

**Test ID: BACKLIGHT-005**

#### 9.6.1 Objective

Investigate the electrical and optical behavior of the LED
backlight at increased operating currents using the original
external backlight cable.

The investigation focuses on these objectives.

- Evaluate brightness at reduced external resistance.
- Record the LED forward voltage at higher currents.
- Estimate the operating current from measured
  resistor voltage drops.
- Investigate changes in illumination uniformity.
- Establish an experimental operating point for subsequent
  ESP32 display testing.
- Evaluate the influence of temporary electrical connections.

#### 9.6.2 Test Configuration

| Parameter | Configuration |
|---|---|
| Power supply | ELEGOO breadboard power supply |
| Nominal supply voltage | 5 V DC |
| Measurement instrument | BENNING MM 3 |
| Positive connection | Original red backlight wire (A) |
| Negative connection | Original black backlight wire (K) |
| CN1 pin 19 | Disconnected |
| CN1 pin 20 | Disconnected |
| External current limitation | 10 Ω resistors connected in series |
| Onboard current limitation | Inactive in this configuration |
| Test environment | Temporary breadboard assembly |

The original backlight cable was selected for the extended
investigation.

The onboard resistor network remained physically unchanged
throughout the investigation.

#### 9.6.3 External Resistor Configurations

The available 10 Ω resistors were connected in series to
produce different external resistance values.

| Configuration | Number of resistors | Nominal resistance |
|---|---:|---:|
| A | 5 | 50 Ω |
| B | 4 | 40 Ω |
| C | 3 | 30 Ω |
| D | 2 | 20 Ω |
| E | 1 | 10 Ω |

The external resistance was progressively reduced while
observing backlight operation and illumination uniformity.

Every recorded test used an external series resistor.

#### 9.6.4 Improved Current Measurement Method

Earlier current calculations were based on the nominal
supply voltage and measured LED forward voltage.

The investigation of contact resistance demonstrated that
this approach can introduce significant errors.

For the extended investigation, the voltage drop across
an individual 10 Ω series resistor was measured directly.

The approximate LED current was calculated from the measured voltage drop.

$$
I_{LED} = \frac{V_{10\,\Omega}}{10\ \Omega}
$$

This method reduces the influence of unmeasured voltage
drops elsewhere in the supply path.

The calculation assumes that the resistor has its nominal
resistance and carries the complete LED current.

The current was determined indirectly using the measured
resistor voltage drop.

No direct ammeter measurement was performed.

#### 9.6.5 Extended Measurement Results

| External resistance | LED forward voltage | Voltage across one 10 Ω resistor | Calculated LED current |
|---:|---:|---:|---:|
| 50 Ω | Not recorded | Not recorded | Unknown |
| 40 Ω | Not recorded | Not recorded | Unknown |
| 30 Ω | Not recorded | Not recorded | Unknown |
| 20 Ω | 3.38 V | 0.460 V | 46.0 mA |
| 10 Ω | 3.60 V | 0.610 V | 61.0 mA |

The backlight remained functional throughout the recorded
test configurations.

Electrical values that were not recorded have been left
unspecified to preserve measurement integrity.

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

**LED current**

$$
I_{LED} = \frac{0.460}{10}
$$

$$
I_{LED} = 46.0\ \mathrm{mA}
$$

**LED electrical power**

$$
P_{LED} = 3.38 \times 0.046
$$

$$
P_{LED} = 155.48\ \mathrm{mW}
$$

**Combined external resistor power dissipation**

$$
P_R = 0.046^2 \times 20
$$

$$
P_R = 42.32\ \mathrm{mW}
$$

**Power dissipation per resistor**

$$
P_{R10} = 21.16\ \mathrm{mW}
$$

The overall brightness increased while the uneven
illumination remained visible.

#### 9.6.7 Detailed Analysis – 10 Ω Configuration

A single external 10 Ω resistor was connected in series
with the original backlight cable.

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
I_{LED} = 61.0\ \mathrm{mA}
$$

**LED electrical power**

$$
P_{LED} = 3.60 \times 0.061
$$

$$
P_{LED} = 219.60\ \mathrm{mW}
$$

**External resistor power dissipation**

$$
P_R = 0.061^2 \times 10
$$

$$
P_R = 37.21\ \mathrm{mW}
$$

**Combined calculated LED and resistor power**

$$
P_{LED+R} = 219.60 + 37.21
$$

$$
P_{LED+R} = 256.81\ \mathrm{mW}
$$

This value excludes power dissipation in wiring,
connectors and other parasitic resistances.

#### 9.6.8 Electrical Comparison

| Parameter | 20 Ω configuration | 10 Ω configuration |
|---|---:|---:|
| LED forward voltage | 3.38 V | 3.60 V |
| LED current | 46.0 mA | 61.0 mA |
| LED electrical power | 155.48 mW | 219.60 mW |
| External resistor power | 42.32 mW | 37.21 mW |
| Combined LED and resistor power | 197.80 mW | 256.81 mW |

Reducing the external resistance from 20 Ω to 10 Ω
resulted in the following calculated changes.

| Parameter | Change |
|---|---:|
| External resistance | −50.0% |
| LED forward voltage | +6.5% |
| LED current | +32.6% |
| LED electrical power | +41.2% |

The measurements demonstrate that reducing the external
series resistance does not produce a proportional increase
in LED current.

The readings alone cannot separate the effects of the LED current–voltage curve, supply variation and wiring losses.

#### 9.6.9 Voltage Balance and Parasitic Resistance

The recorded voltage drops do not account for the complete
nominal supply voltage.

| Parameter | 20 Ω configuration | 10 Ω configuration |
|---|---:|---:|
| Nominal supply voltage | 5.00 V | 5.00 V |
| LED forward voltage | 3.38 V | 3.60 V |
| External resistor voltage | 0.92 V | 0.61 V |
| Combined accounted voltage | 4.30 V | 4.21 V |
| Difference from nominal supply | 0.70 V | 0.79 V |

Assuming an actual supply voltage of exactly 5.00 V,
the remaining voltage difference would correspond to
the following additional series resistance.

$$
R_{additional} =
\frac{V_{supply}-V_{LED}-V_R}{I_{LED}}
$$

| Configuration | Estimated additional resistance |
|---|---:|
| 20 Ω | 15.22 Ω |
| 10 Ω | 12.95 Ω |

These values are estimates based on the nominal supply
voltage.

The actual supply voltage was not recorded simultaneously
with the final measurements.

Several factors could contribute.

- Breadboard contact resistance.
- Temporary cable connections.
- Connector contact resistance.
- Supply voltage variation under load.
- Measurement uncertainty.
- Resistor tolerance.

The additional resistance must not be considered a reliable
or intentional current-limiting component.

> [!WARNING]
> Replacing the temporary breadboard assembly with soldered
> connections or low-resistance wiring may significantly
> increase the LED operating current.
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

The extended tests produced these observations.

- Increasing LED current improved overall brightness.
- One side of the display remained visibly darker.
- Uneven illumination persisted at higher operating currents.
- The complete display area remained illuminated.
- No complete loss of illumination was observed.

The brightness difference between opposite sides could
not be eliminated by increasing the total LED current
within the tested range.

The root cause remains undetermined.

#### 9.6.11 Current Experimental Configuration

The following configuration was retained for subsequent
supervised development tests.

| Parameter | Current experimental configuration |
|---|---|
| Supply | Nominal 5 V DC |
| Connection | Original external backlight cable |
| External series resistor | 10 Ω |
| LED forward voltage | 3.60 V |
| Calculated LED current | 61.0 mA |
| LED electrical power | 219.60 mW |
| External resistor dissipation | 37.21 mW |
| CN1 pin 19 | Disconnected |
| CN1 pin 20 | Disconnected |
| Brightness | Satisfactory for initial testing |
| Illumination uniformity | Uneven |
| Continuous operation qualification | Pending |

The experimental configuration was retained to support
initial LCD controller and ESP32 integration testing.

Further reduction of the external series resistance was
discontinued.

#### 9.6.12 Test Conclusions

The extended investigation established the following
experimental findings.

- The backlight remained functional with external series
  resistance values between 50 Ω and 10 Ω.
- A calculated LED current of approximately 61 mA was
  achieved in the final temporary configuration.
- LED forward voltage increased with operating current
  between the two recorded measurement points.
- Overall brightness improved.
- Uneven illumination remained present.
- Additional voltage losses within the test setup
  require further investigation.

The following parameters remain unverified.

- Manufacturer-rated LED current.
- Maximum continuous operating current.
- Maximum permissible LED voltage.
- Long-term thermal stability.
- Internal LED current distribution.
- Operating current with permanent wiring.
- Suitability of a 10 Ω resistor in the final circuit.
- Original backlight driver specifications.

> [!IMPORTANT]
> The recorded 61 mA operating point represents an
> experimental measurement under the existing temporary
> wiring conditions.
>
> The 10 Ω resistor value has not been qualified for
> permanent operation or use in a production circuit.

**Overall result — Functional verification passed.**

Continuous operation and final electrical dimensioning
remain pending.

## 10. Electrical Power Calculations

### 10.1 LED Power Dissipation

The approximate electrical power delivered to the LED assembly is given by the following equation.

$$
P_{LED} = V_{LED} \times I_{LED}
$$

### 10.2 External Resistor Power Dissipation

The power dissipated by the external series resistor is given by the following equation.

$$
P_R = I_{LED}^2 \times R
$$

### 10.3 Calculated Power Consumption

The first three rows use the nominal 5.00 V supply and assume negligible wiring losses. The last two use a measured voltage drop across one nominal 10 Ω resistor. Each row describes a test using the original A/K cable.

| External resistance | LED power | External resistor power | Combined LED and resistor power |
|---:|---:|---:|---:|
| 330 Ω | 18.86 mW | 16.59 mW | 35.45 mW |
| 220 Ω | 28.19 mW | 23.63 mW | 51.82 mW |
| 100 Ω | 61.34 mW | 46.66 mW | 108.00 mW |
| 20 Ω | 155.48 mW | 42.32 mW | 197.80 mW |
| 10 Ω | 219.60 mW | 37.21 mW | 256.81 mW |

The combined power excludes all losses outside the LED assembly and external resistors. Rounding reflects the calculation and does not indicate instrument accuracy.

### 10.4 Current Experimental Operating Point

The initial 100 Ω setup served as a baseline. The latest bench configuration comes from BACKLIGHT-005, section 9.6.7.

| Parameter | Latest bench observation |
|---|---|
| Connection | Original red A and black K wires |
| CN1 pins 19 and 20 | Both disconnected |
| Supply | Nominal 5 V DC |
| External series resistor | 10 Ω |
| Measured voltage across A/K | 3.60 V |
| Measured voltage across the resistor | 0.610 V |
| Estimated LED current | 61 mA |
| Total power drawn from supply | Unverified |

The two voltage readings add up to 4.21 V. The difference from the nominal supply is 0.79 V. The supply voltage under load was not recorded at this operating point. Repeat the measurements after any wiring change before assessing continuous operation.

## 11. LED Forward Voltage Characteristics

| External resistance | Estimated LED current | Measured A/K voltage | Basis for current estimate |
|---:|---:|---:|---|
| 330 Ω | 7.09 mA | 2.66 V | Nominal supply minus A/K voltage |
| 220 Ω | 10.36 mA | 2.72 V | Nominal supply minus A/K voltage |
| 100 Ω | 21.60 mA | 2.84 V | Nominal supply minus A/K voltage |
| 20 Ω | 46.0 mA | 3.38 V | 0.460 V across one 10 Ω resistor |
| 10 Ω | 61.0 mA | 3.60 V | 0.610 V across one 10 Ω resistor |

Higher estimated current coincided with higher measured A/K voltage. The first three estimates may overstate current because they assign the entire remaining supply voltage to the external resistor. The last two estimates depend on the resistance of the individual component.

These observations do not establish a calibrated current–voltage curve, a maximum current or the operating point for a direct 5 V feed through CN1 pin 19.

## 12. Uneven Illumination Investigation

**Test ID: BACKLIGHT-003**

### 12.1 Initial Observation

During operation with a 100 Ω external series resistor, the display exhibited uneven illumination.

One side of the display appeared noticeably brighter than the opposite side.

The difference was visible from both the front and rear of the display assembly.

### 12.2 Visual Inspection

The following observations were recorded.

- Uneven brightness across the display surface
- Increased light emission near one PCB edge
- Reduced light emission near the opposite PCB edge
- Visible illumination across the complete display area

The LED assembly remained functional throughout the recorded tests.

### 12.3 Electrical Measurement Points

Four accessible solder connections were identified near the opposite edges of the PCB.

Two measurement points were located on each side.

The black backlight wire was used as the voltage reference.

| Measurement point | Voltage |
|---|---:|
| Brighter side – upper terminal | 0.0 V |
| Brighter side – lower terminal | 2.8 V |
| Dimmer side – upper terminal | 2.8 V |
| Dimmer side – lower terminal | 0.0 V |

The terminal polarity was mirrored between the opposite sides.

### 12.4 Continuity Measurements

The power supply was disconnected before performing resistance measurements.

| Connection | Resistance |
|---|---:|
| Brighter side upper → Dimmer side lower | 0.3 Ω |
| Brighter side lower → Dimmer side upper | 0.3 Ω |

The measured resistance confirms low-resistance connections between corresponding opposite-side terminals.

### 12.5 Reconstructed Electrical Relationship

```mermaid
flowchart TD
    A["Positive LED supply"]
    K["Negative LED supply"]
    B1["Brighter side lower terminal"]
    B2["Brighter side upper terminal"]
    D1["Dimmer side upper terminal"]
    D2["Dimmer side lower terminal"]

    A --- B1
    A --- D1
    K --- B2
    K --- D2
```

The diagram illustrates the measured electrical continuity.

The number of internal LED strings, individual LED connections and optical construction remain unknown.

### 12.6 Interpretation

The measured voltages and continuity readings establish that both sides have access to approximately the same supply potentials.

A complete interruption of either measured supply path is therefore unlikely.

Equal terminal voltages do not establish equal current distribution between individual LED branches.

The current through each internal LED branch has not been measured independently.

### 12.7 Follow-up at Higher Current

In BACKLIGHT-005 the display appeared brighter at the 10 Ω setting than at 20 Ω. One side remained visibly darker. No fixed-exposure comparison or luminance measurement was available to quantify the difference.

## 13. Potential Causes of Uneven Illumination

Several possible explanations remain under consideration.

### 13.1 Unequal LED Current Distribution

Parallel LED branches may exhibit different forward voltage characteristics.

Small differences in individual LED characteristics can result in unequal current distribution.

This effect may become visible at relatively low total operating currents.

The internal LED topology must be established before this hypothesis can be confirmed.

### 13.2 LED Aging

The display PCB carries a 201407A date marking.

The operating history of the recovered display is unknown.

Aging could affect the assembly in several ways.

- Reduced luminous output
- Changes in forward voltage
- Unequal brightness degradation
- Changes in optical efficiency
- Increased internal contact resistance

No specific aging-related failure has been confirmed.

### 13.3 Partial LED Failure

An individual LED or internal branch may have failed while the remaining backlight continues to operate.

The electrical continuity of the external terminals cannot exclude an internal LED failure.

Further investigation would require additional access to the backlight assembly.

### 13.4 Optical Light-Guide Characteristics

The observed brightness distribution may originate from the optical construction of the display.

Several factors could contribute.

- Edge-mounted LED placement
- Light-guide geometry
- Diffuser characteristics
- Reflective layer degradation
- Mechanical displacement
- Local contamination
- Unequal optical coupling

The optical assembly has not been disassembled.

### 13.5 Operation Below Nominal Current

The initial 100 Ω test gave an estimated 21.6 mA. The latest 10 Ω test gave approximately 61 mA. The brightness difference persisted at both settings. The intended current is unknown, so the observations cannot establish whether either setting falls below the design current.

The 7.5 Ω network provides an alternative supply path. Its resistance alone cannot establish the intended supply voltage or the rated backlight current.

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

## 14. Experimental Operating Limits

The manufacturer’s LED current rating remains unknown. Neither the 61 mA estimate nor the hypothetical resistor power limit in section 5.3 establishes a safe continuous LED current.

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

The existing experimental measurements must not be interpreted as manufacturer-approved operating specifications.

> [!WARNING]
> Do not connect the external backlight cable directly to a 5 V supply.
>
> The onboard resistor network did not provide measurable current limitation during the external cable test.
>
> Additional current characterization requires a controlled current source or a suitable current-limited laboratory power supply.

## 15. Proposed ESP32 Brightness Control

A future implementation may use pulse-width modulation to provide software-controlled backlight brightness.

The backlight must be driven through an appropriate external switching stage.

The ESP32 GPIO will provide the control signal.

### 15.1 Proposed Architecture

```mermaid
flowchart TD
    PSU["External 5 V"]
    RES["Current-limiting resistor"]
    LED["LED backlight"]
    MOS["Logic-level N-channel MOSFET"]
    GND["Common ground"]
    ESP["ESP32 PWM output"]
    GATE["Gate resistor"]
    PULL["Gate pull-down resistor"]

    PSU --> RES
    RES --> LED
    LED --> MOS
    MOS --> GND
    ESP --> GATE
    GATE --> MOS
    GATE --- PULL
    PULL --- GND
```

The proposed circuit uses low-side switching.

The LED cathode connection and any additional ground paths must be verified before implementing this configuration.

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

- MOSFET suitable for 3.3 V gate drive
- Defined gate potential during ESP32 startup
- External LED current limitation
- Common ground reference
- Verified LED peak current
- Suitable PWM frequency
- Verification of switching behavior
- Evaluation of visible flicker

PWM brightness control does not eliminate the requirement for LED current limitation.

The instantaneous LED current must remain within the permissible operating range.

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
- [x] Estimate current from the voltage across a single 10 Ω resistor.
- [x] Record the 20 Ω and 10 Ω A/K test results.
- [ ] Measure LED current directly.
- [ ] Record loaded supply, resistor and A/K voltages under stable conditions.
- [ ] Locate voltage losses along the supply and return leads.
- [ ] Recheck current after replacing temporary connections.
- [ ] Validate the permanent current limiter and thermal behavior.
- [ ] Determine the internal LED configuration.
- [ ] Establish the rated operating current.
- [ ] Evaluate temperature-dependent current variation.

### 16.2 Optical Characterization

- [x] Compare illumination visually at 20 Ω and 10 Ω.
- [ ] Record photographs under controlled lighting conditions.
- [ ] Compare brightness distribution at verified operating currents.
- [ ] Evaluate brightness uniformity using fixed camera exposure.
- [ ] Investigate possible optical degradation.
- [ ] Determine whether individual LED branches are inactive.

### 16.3 ESP32 Integration

- [ ] Select a suitable switching transistor.
- [ ] Design the PWM control circuit.
- [ ] Verify switching behavior.
- [ ] Implement firmware brightness control.
- [ ] Measure power consumption at different brightness levels.
- [ ] Perform extended operating tests.

## 17. Current Conclusions

### Confirmed Findings

- BACKLIGHT-001 verified the external cable polarity. The red wire connects to A and the black wire to K. With both optional CN1 pads disconnected, R17 and R18 showed no measurable drop. The cable requires external current limiting.
- BACKLIGHT-002 established the 100 Ω baseline of 2.84 V across A/K and an estimated 21.6 mA at a nominal 5 V.
- BACKLIGHT-003 found low resistance between corresponding terminals on opposite edges. One side remained darker.
- BACKLIGHT-004 verified that CN1 pin 19 feeds A through R17 and R18. The two nominal 15 Ω resistors form a 7.5 Ω parallel network. The test used additional series resistance and K as the return. Pin 20 remained disconnected.
- BACKLIGHT-005 recorded 3.38 V across A/K at an estimated 46 mA and 3.60 V at an estimated 61 mA. Overall brightness improved, but the difference between sides persisted.

### Interpretation

The measured dimensions are consistent with 1206 resistors. Their exact power rating remains unknown. Contact resistance may explain part of the observed voltage losses. The original host circuit was unavailable for comparison.

### Unverified Findings

- Manufacturer ratings, original driver and intended voltage at pin 19.
- Function of CN1 pin 20 and optional jumper settings.
- Internal LED topology, branch currents and cause of uneven illumination.
- Current repeatability with permanent wiring and suitability of the 10 Ω resistor.
- Thermal stability, continuous operation and PWM control.

## 18. Related Documentation

- [Hardware Analysis](hardware-analysis.md)
- [Component Identification](component-identification.md)
- [Connector Pinout](pinout.md)
- [Power Supply Analysis](power-supply.md)
- [Contrast Control](contrast-control.md)
- [Temperature Sensor](temperature-sensor.md)
- [ESP32 Integration](esp32-integration.md)
- [Test Results](test-results.md)

---

**Backlight operation verified under bench conditions.**

Nominal operating current, illumination uniformity and electronic brightness control remain under investigation.
