# dsPIC30F Smart Garden Controller

> **Course:** Applied Electronics (4th Year, BSc)  
> **Timeline:** Spring 2026  
> **Tools:** MPLAB X IDE, MPLAB XC16 (C)  

Embedded C firmware for an automated garden watering and monitoring system developed on the **EasyPIC v7** development board using the **dsPIC30F4013** microcontroller.

## System Overview & Peripherals
The project integrates multiple analog and digital peripherals into a single interactive control system:
* **Microcontroller & Board:** dsPIC30F4013 on EasyPIC v7 Connectivity development board
* **User Interface:** GLCD touchscreen display for status monitoring and user control
* **Actuator:** Servo motor (watering valve / mechanism control)
* **Sensors:**
  * Photoresistor (LDR) for ambient light detection
  * PIR sensor for motion detection
  * MQ-3 analog gas/alcohol sensor (used to simulate soil moisture sensing via ADC)

## Repository Structure
* `/Firmware` — Modular C source (`.c`) and header (`.h`) files written for MPLAB XC16.
