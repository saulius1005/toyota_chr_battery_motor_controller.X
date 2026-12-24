# PWM Signal Generation for Two Different Types of Motors

This project demonstrates PWM signal generation and speed control for two different types of automotive cooling fans using an **ATtiny102 microcontroller**.

The hardware is based on:
- ATtiny102 microcontroller
- LM7805 voltage regulator (or similar)
- BC548 NPN transistor (or similar)
- Two potentiometers for motor speed adjustment

<img width="640" height="480" alt="vwtj" src="https://github.com/user-attachments/assets/34071ebd-1d6b-4225-b49c-463cadaf0d52" />


The module supports two types of motors:
1. Toyota C-HR 2019 hybrid battery cooling fan (brushless DC motor).

<img width="50%" height="50%" alt="Ekrano kopija 2026-12-24 172215" src="https://github.com/user-attachments/assets/96bca148-e9d9-4227-8dbf-40a1e207a002" />

   
3. VW Golf V radiator cooling fan assembly (brushed DC motor).

   <img width="50%" height="50%" alt="Ekrano kopija 2026-12-24 172400" src="https://github.com/user-attachments/assets/34b87bd4-30c3-425f-b14a-1a8f667ad5d7" />


---

## 1. Toyota C-HR 2019 Hybrid Battery Cooling Fan (BLDC)

<text></text>

This motor comes from a 2019 Toyota C-HR hybrid vehicle. Its original purpose was to cool the lithium-ion battery.

It is a brushless DC (BLDC) motor with four connections:

| Pin | Signal | Description |
|---|---|---|
| 1 | FP0 | Motor speed signal output |
| 2 | IG0 | +12V power supply |
| 3 | GND0 | Ground |
| 4 | SI0 | PWM control input |

### PWM Control Characteristics

During testing, the following PWM characteristics were identified:

- **PWM period:** 1.8–10 ms.
- **Minimum operating duty cycle:** 15%.
- **Maximum operating duty cycle:** 85%.
- **PWM signal voltage:** 5V logic level.

PWM signals outside the specified period range have no effect, and the motor does not start.

Increasing the duty cycle beyond 85% does not increase motor speed. The speed remains unchanged up to approximately 99%.

**Important:** When the duty cycle reaches 100%, the motor stops immediately. Therefore, a 100% duty cycle should be avoided.

### Speed Feedback (FP0)

Although the FP0 speed feedback signal is not used by the firmware, its operation was also tested.

The following characteristics were identified:

- Open-collector output.
- An external pull-up resistor between +5V and FP0 is required.
- The motor generates 5 pulses per revolution.
- Measured motor speed range: approximately 576–2520 RPM.

### Airflow Cross-Section Estimation

The air inlet has a circular cross-section with a diameter of 81 mm:

- Inlet area: approximately 5153 mm².

The outlet has rectangular dimensions of 40 × 90 mm:

- Outlet area: 3600 mm².

Based on these cross-sectional areas, the air velocity at the outlet could theoretically be approximately **43.1% higher** than at the inlet, assuming constant volumetric airflow and negligible leakage.

This is only a theoretical estimate, not an experimentally verified airflow measurement.

---

## 2. VW Golf V Cooling Fan Assembly (Brushed DC Motors)

This assembly comes from a VW Golf V and consists of two brushed DC cooling fans mounted in a common shroud.

The larger fan contains an integrated motor control module, commonly designated **J293** in VW documentation.

The smaller fan is connected in parallel with the larger one and does not require separate control.

### Connector Pinout

| Pin | Signal | Description |
|---|---|---|
| 1 | +12V | Main power supply |
| 2 | +12V (Ignition) | Ignition-switched power supply |
| 3 | PWM | PWM control input |
| 4 | GND | Ground |

### PWM Control Characteristics

Due to the relatively large size of this fan assembly, extensive testing was not possible.

However, the following characteristics were identified:

- **PWM frequency:** approximately 25 Hz.
- The actual tested frequency was approximately 23 Hz.
- A 500 Hz PWM signal was tested but proved unsuitable.

If the PWM frequency is incorrect, or if the PWM control signal is completely disconnected, the motor does not respond immediately.

Instead, it remains inactive for approximately 8–10 seconds and then gradually accelerates to maximum speed.

This behavior appears to be an emergency operating mode (failsafe mode).

### PWM Signal Requirements

The PWM control input must be driven using an **open-collector/open-drain configuration**.

Suitable switching components include:
- NPN transistor.
- N-channel MOSFET.

The J293 control module already contains the required internal pull-up resistor, so no additional external pull-up resistor is necessary.

---

## 3. Firmware Operation

After all peripherals are initialized, the firmware continuously reads the ADC channel connected to the potentiometer.

The ADC value is then processed and converted into a PWM signal used to control the selected motor.

Two different PWM generation methods are implemented, depending on the motor type.

### 3.1. VW Fan – Software PWM

The VW cooling fan is controlled using software-generated PWM.

Main characteristics:

- **PWM frequency:** approximately 23.3 Hz.
- **Duty cycle adjustment range:** 15–90%.

A state machine is used to control the PWM signal timing instead of using blocking delay functions.

The state machine consists of three main operations:

1. ADC value interpretation and duty cycle calculation.
 ```c
case SET:
      if(adc_result > 870) //if more than 85% set at this point other if reach top motor will stop. Actually nothing changes after 85%, but it possible change up to 99% and when reach 100% motor will stop!
          High = 870; //set top as 85%
      else if (adc_result < 102)
          High = 102; //set low as 10%
      else
          High = adc_result;

      Low = 1023 - High;
      PORTB |= (1<<DDB3); //set high pwm signal
      DC1.ticks = 0;
      DC1.state = COUNTH;
  break;
 ```
2. HIGH signal state handling.
 ```c
case COUNTH:           
      if(DC1.ticks == High){ //
          PORTB &= ~(1<<DDB3); //set low pwm signal
          DC1.ticks = 0;
          DC1.state = COUNTL;
      }
      else
          DC1.ticks++;
  break;
 ```
3. LOW signal state handling.
 ```c
  case COUNTL:           
      if(DC1.ticks == Low){
          DC1.ticks = 0;
          DC1.state = SET;
      }
      else
          DC1.ticks++;            
  break;
 ```

This approach allows PWM generation without blocking delays and provides better control over the timing of individual signal states.

### 3.2. Toyota Fan – Hardware PWM

The Toyota BLDC fan is controlled using the ATtiny102 hardware Timer/Counter in **10-bit Phase Correct PWM mode**.

The 10-bit resolution was selected primarily for compatibility with the 10-bit ADC.

This allows ADC readings to be used directly as PWM values without additional scaling or interpretation.

Two possible configurations are available:

**Option A – 10-bit Phase Correct PWM**

- Timer prescaler: 8.
- Calculated PWM frequency: approximately 488 Hz.
- Actual measured frequency: approximately 511 Hz.
- PWM period: approximately 1.96 ms.

This configuration produces a PWM period close to the minimum operating period required by the Toyota fan (approximately 1.8 ms).

**Option B – 10-bit Fast PWM**

- Timer prescaler: 64.
- PWM frequency: approximately 130 Hz.
- PWM period: approximately 7 ms.

Both configurations provide PWM periods within the experimentally identified operating range of the Toyota fan.

---

## 4. Microcontroller Clock Configuration

All timer frequency calculations and configurations are based on the following CPU clock frequency:

```c
#define F_CPU 8000000UL
```

**F_CPU = 8 MHz**

Changing the CPU clock frequency requires recalculating the corresponding timer and PWM settings.

---

## 5. Notes

The motor characteristics described in this README are based on practical testing.

Some parameters, especially those related to the VW J293 control module, have not been fully characterized.

The airflow velocity calculation for the Toyota fan is theoretical and should not be considered a measured performance value.
