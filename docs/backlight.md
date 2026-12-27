# LED Backlight Investigation

## 1. Overview

This document describes the electrical characterization and functional investigation of the LED backlight installed in the Nely NT-G2401281A-FFSESW-NY graphical LCD module.

The original electrical specifications of the backlight were unavailable during the investigation.

The primary objectives are:

- Identify the backlight connections.
- Reconstruct the onboard current-limiting circuitry.
- Determine the relationship between supply voltage and LED current.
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
| External resistor testing | Completed |
| Experimental current calculation | Completed |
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
| CN1 pin 19 | Alternative connection | Partially verified |
| CN1 pin 20 | Alternative connection | Unverified |

### 5.1 Resistor Identification

Both R17 and R18 carry the SMD marking `150`.

Using the standard three-digit resistor marking convention:

$$
R = 15 \times 10^0
$$

$$
R = 15\ \Omega
$$

Each resistor therefore has a nominal resistance of 15 Ω.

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

The equivalent resistance of two parallel resistors is calculated as:

$$
R_{EQ} = \frac{R_{17} \times R_{18}}{R_{17}+R_{18}}
$$

Using the nominal component values:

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

### Test ID: BACKLIGHT-001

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

If the complete measured supply current had passed through the onboard parallel resistor network, the expected voltage drop would have been:

$$
V_R = I \times R
$$

$$
V_R = 0.0216 \times 7.5
$$

$$
V_R = 0.162V
$$

The expected voltage drop would therefore have been approximately 162 mV.

No corresponding voltage drop was measured across either resistor.

### 7.5 Result

The onboard 15 Ω resistors do not provide measurable current limitation in the tested external cable configuration.

External current limiting must be retained when operating the backlight through this connection.

This finding applies to the investigated PCB configuration with CN1 pins 19 and 20 disconnected.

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

### Test ID: BACKLIGHT-002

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

## 10. Electrical Power Calculations

### 10.1 LED Power Dissipation

The approximate electrical power delivered to the LED assembly is calculated as:

$$
P_{LED} = V_{LED} \times I_{LED}
$$

### 10.2 External Resistor Power Dissipation

The power dissipated by the external series resistor is calculated as:

$$
P_R = I_{LED}^2 \times R
$$

### 10.3 Calculated Power Consumption

| Resistance | LED power | Resistor power | Total supply power |
|---:|---:|---:|---:|
| 330 Ω | 18.86 mW | 16.59 mW | 35.45 mW |
| 220 Ω | 28.19 mW | 23.63 mW | 51.82 mW |
| 100 Ω | 61.34 mW | 46.66 mW | 108.00 mW |

The calculated values assume a constant 5.00 V supply and nominal resistor values.

### 10.4 Current Experimental Operating Point

| Parameter | Value |
|---|---:|
| Supply voltage | 5.00 V |
| External series resistance | 100 Ω |
| LED forward voltage | 2.84 V |
| Calculated current | 21.60 mA |
| LED electrical power | 61.34 mW |
| External resistor dissipation | 46.66 mW |
| Total electrical input power | 108.00 mW |

This operating point provides sufficient brightness for further display development.

The rated continuous operating current of the original LED assembly remains unknown.

## 11. LED Forward Voltage Characteristics

The recorded measurements demonstrate an increase in forward voltage with increasing current.

| Current | Forward voltage |
|---:|---:|
| 7.09 mA | 2.66 V |
| 10.36 mA | 2.72 V |
| 21.60 mA | 2.84 V |

The observed behavior is consistent with the nonlinear current-voltage characteristics of an LED assembly.

The measurements are insufficient to establish the complete current-voltage characteristic or the maximum permissible current.

Extrapolating the current using a constant LED forward voltage would produce inaccurate results at higher operating currents.

## 12. Uneven Illumination Investigation

### Test ID: BACKLIGHT-003

### 12.1 Initial Observation

During operation with a 100 Ω external series resistor, the display exhibited uneven illumination.

One side of the display appeared noticeably brighter than the opposite side.

The difference was visible from both the front and rear of the display assembly.

### 12.2 Visual Inspection

The following observations were recorded:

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

Potential aging effects include:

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

The experimental current of approximately 21.6 mA may be below the intended operating current of the complete backlight assembly.

The onboard 7.5 Ω equivalent resistance suggests that an alternative supply configuration was considered during the original PCB design.

However, the resistor values alone do not establish the original supply voltage or the rated backlight current.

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

The original manufacturer-specific LED current rating has not been obtained.

The following parameters remain unknown:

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
- [ ] Measure LED current directly.
- [ ] Determine the internal LED configuration.
- [ ] Establish the rated operating current.
- [ ] Evaluate temperature-dependent current variation.

### 16.2 Optical Characterization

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

- The LED backlight is functional.
- The red wire is connected to the LED anode.
- The black wire is connected to the LED cathode.
- R17 and R18 each have a nominal resistance of 15 Ω.
- The measured parallel resistance is 7.5 Ω.
- The onboard resistors exhibited no measurable voltage drop during external cable operation.
- External current limitation is necessary for the tested configuration.
- The backlight operates at approximately 2.84 V and 21.6 mA with a 100 Ω external resistor and nominal 5 V supply.
- Opposite-side terminals exhibit corresponding supply voltages.
- Uneven illumination is present.

### Probable Findings

- The onboard resistor network supports an alternative backlight supply configuration.
- The original host system may have provided external current regulation.
- The recovered display may have operated at a different nominal backlight current.

### Unverified Findings

- Maximum permissible LED current.
- Original backlight current.
- Internal LED topology.
- Individual LED branch currents.
- Root cause of uneven illumination.
- Suitability of the proposed PWM control circuit.
- Long-term operating stability.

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

Investigation status: Backlight operation verified.

Nominal operating current, illumination uniformity and electronic brightness control remain under investigation.