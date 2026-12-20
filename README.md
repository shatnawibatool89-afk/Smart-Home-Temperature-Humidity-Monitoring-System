# Smart Home Temperature and Humidity Monitoring System

## Project Overview

An Arduino-based embedded system designed to monitor temperature and humidity levels in a smart home environment. The system collects sensor readings, records them with date and time, and provides alerts when the measured values exceed predefined limits.

## Features

- Real-time temperature and humidity monitoring.
- Date and time tracking using an RTC module.
- Automatic data logging to an SD card.
- Storage of sensor readings in CSV format.
- Display of the last three recorded readings using a push button.
- Audible alerts using a buzzer when temperature or humidity exceeds the specified limits.
- Separate logging of alarm events.

## Hardware Components

- Arduino Mega
- DHT22 Temperature and Humidity Sensor
- DS1307 Real-Time Clock (RTC) Module
- SD Card Module
- Push Button
- Buzzer

## Software and Technologies

- C++
- Arduino IDE
- Wokwi Simulator

## Alarm Thresholds

- Maximum temperature: 27°C
- Minimum humidity: 40%
- Maximum humidity: 60%

## Data Storage

The system stores monitoring data in `data.csv` and alarm events in `alarms.csv` on the SD card.

## Simulation

The project was designed and tested using the Wokwi online simulator.

[View the Wokwi Simulation](https://wokwi.com/projects/451166525426313217)

## Project Status

Completed and tested in simulation.

## Project Goal

The goal of this project is to demonstrate the use of embedded systems, sensor integration, real-time monitoring, and data logging to support smart home applications.
