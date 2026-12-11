# Low-Cost Fall Detection System for Elderly People

## Project Overview

Falls are a major concern among elderly people, especially when they are alone and immediate assistance is not available. This project focuses on developing a low-cost, portable and wearable fall detection system that automatically detects falls and sends emergency alerts along with available location information to caregivers.

The project was carried out in two stages: software analysis using the SisFall dataset and real-time hardware implementation using ESP32 and MPU6050.

Initially, different machine learning algorithms were trained and evaluated. Based on the results and further analysis, the original EMFFD algorithm was studied and modified to develop the Improved EMFFD algorithm.

The Improved EMFFD algorithm considers acceleration magnitude, orientation change, gyroscope peak magnitude and post-impact stability for fall detection.

The final prototype combines fall detection, GPS and smartphone-based location tracking, Wi-Fi communication and Telegram emergency alerts.

This project contributes towards Sustainable Development Goal 3 (SDG 3) – Good Health and Well-Being.

## Project Objectives

- To analyse fall and normal activity data using the SisFall dataset.
- To implement and evaluate different machine learning algorithms.
- To study the limitations of the original EMFFD algorithm.
- To develop an Improved EMFFD algorithm using four motion parameters.
- To collect and analyse real-time accelerometer and gyroscope data.
- To implement the Improved EMFFD algorithm on ESP32.
- To obtain indoor location using a smartphone application.
- To obtain outdoor location using a GPS module.
- To automatically select the available location source.
- To send emergency alerts with location information through Telegram.
- To develop a low-cost and portable wearable prototype.

## Project Methodology

The project was developed through the following stages:

1. SisFall dataset collection and preprocessing.
2. Participant-based dataset splitting.
3. Statistical feature extraction.
4. Machine learning model training and evaluation.
5. Hyperparameter tuning and probability threshold optimization.
6. Real-time sensor data collection using ESP32 and MPU6050.
7. Analysis of normal daily activity data.
8. Study and implementation of the original EMFFD algorithm.
9. Analysis of false positives and false negatives.
10. Development of the Improved EMFFD algorithm.
11. Threshold optimization and performance evaluation.
12. Real-time implementation on ESP32.
13. Indoor smartphone-based location tracking.
14. Outdoor GPS-based location tracking.
15. Telegram emergency alert integration.
16. Final hybrid system integration and prototype testing.

## Dataset

The SisFall dataset was used for training and evaluating the fall detection algorithms.

The dataset contains fall activities and activities of daily living performed by young and elderly participants.

Six motion sensor channels were considered:

| Channel | Description |
|---|---|
| AX | Acceleration along X-axis |
| AY | Acceleration along Y-axis |
| AZ | Acceleration along Z-axis |
| GX | Angular velocity along X-axis |
| GY | Angular velocity along Y-axis |
| GZ | Angular velocity along Z-axis |

The activities were classified into two categories:

- Normal activity
- Fall activity

Participant-based splitting was performed to separate the training, validation and testing datasets without participant overlap.

Dataset reference:

https://doi.org/10.3390/s17010198

## Data Preprocessing and Feature Extraction

The raw sensor data was extracted from the SisFall dataset and processed for machine learning implementation.

The preprocessing steps included:

- Loading sensor data.
- Extracting accelerometer and gyroscope channels.
- Assigning fall and normal activity labels.
- Participant-based dataset splitting.
- Windowing of sensor data.
- Statistical feature extraction.
- Feature scaling where required.

Initially, four statistical features were extracted from each of the six sensor channels:

- Mean
- Standard deviation
- Minimum
- Maximum

This resulted in a total of 24 statistical features.

During further machine learning experiments, the number of features was increased from 24 to 32 to study improvements in fall detection performance.

## Machine Learning Implementation

The following machine learning and deep learning algorithms were implemented and evaluated:

- K-Nearest Neighbors (KNN)
- Random Forest (RF)
- One-Dimensional Convolutional Neural Network (1D CNN)
- Histogram-Based Gradient Boosting (HGB)

The models were evaluated using accuracy, precision, recall, F1-score and confusion matrices.

### Initial Machine Learning Results

| Algorithm | Accuracy (%) | Precision (%) | Recall (%) | F1-Score (%) |
|---|---:|---:|---:|---:|
| KNN | 73.46 | 64.49 | 60.91 | 62.65 |
| Random Forest | 79.18 | 76.14 | 62.67 | 68.75 |
| 1D CNN | 78.47 | 74.70 | 62.10 | 67.82 |

These results were obtained using the SisFall validation dataset.

Random Forest achieved the highest initial accuracy among the three models. However, its recall indicated that some actual fall activities were not detected.

![ML Model Comparison](Images/Algorithm_Results/ML_Model_Comparison.png)

### Model Tuning and Threshold Optimization

Further experiments were performed using:

- Hyperparameter tuning.
- Additional feature extraction.
- Feature scaling.
- Probability threshold optimization.
- Histogram-Based Gradient Boosting.

After hyperparameter tuning, Random Forest achieved a validation accuracy of 81.99% with a recall of 56.79%.

Histogram-Based Gradient Boosting was implemented using 32 extracted features.

A probability threshold of 0.30 was selected to give greater importance to fall detection.

The selected threshold achieved a validation recall of 79.92%.

![Probability Threshold Analysis](Images/Algorithm_Results/Probability_Threshold_Analysis.png)

### Histogram-Based Gradient Boosting Test Results

| Metric | Result |
|---|---:|
| Accuracy | 82.98% |
| Precision | 67.33% |
| Recall | 81.42% |
| F1-Score | 73.71% |

Although further optimization improved fall detection recall, missed falls and false alarms were still observed.

This motivated further investigation of a threshold-based fall detection approach suitable for real-time hardware implementation.

![HGB Confusion Matrix](Images/Algorithm_Results/HGB_Confusion_Matrix.png)

## Real-Time Sensor Data Collection

Real-time accelerometer and gyroscope data were collected using ESP32 and MPU6050.

The MPU6050 sensor was calibrated before collecting motion data.

The sensor provided six motion parameters:

AX, AY, AZ, GX, GY and GZ.

An initial CSV file containing 256 samples and six sensor channels was collected and verified.

Further sensor data was collected for normal daily activities, including:

- Sitting and standing
- Bending
- Walking

Arduino Serial Monitor, PuTTY and Python-based CSV collection were used during sensor data collection and analysis.

The collected data was processed to study the motion characteristics of normal activities.

A total of 77 normal activity windows were obtained during one stage of the EMFFD feature analysis.

| Activity | Number of Windows |
|---|---:|
| Sitting and standing | 29 |
| Bending | 29 |
| Walking | 19 |
| Total | 77 |

Each window contained 100 samples.

The collected normal activity data helped in studying motion parameters and understanding the differences between normal movements and fall-related movements.

## Original EMFFD Algorithm

The original EMFFD algorithm was studied and implemented as part of the fall detection analysis.

The algorithm was evaluated using the SisFall dataset to understand its ability to distinguish fall activities from normal activities.

False positive and false negative cases were analysed to identify the limitations of the original approach.

Further analysis was carried out using acceleration magnitude, orientation change, gyroscope peak magnitude and post-impact stability.

Based on this analysis, the original EMFFD algorithm was modified to develop the Improved EMFFD algorithm.

![Original EMFFD Confusion Matrix](Images/Algorithm_Results/Original_EMFFD_Confusion_Matrix.png)

## Improved EMFFD Algorithm

The Improved EMFFD algorithm is a modified threshold-based fall detection algorithm developed as part of this project.

It is not a built-in machine learning algorithm.

The algorithm combines four motion parameters to identify a fall event.

### 1. Acceleration Magnitude

Acceleration magnitude is calculated using acceleration values along the three axes.

A = sqrt(AX² + AY² + AZ²)

It is used to identify sudden acceleration or impact during a fall.

### 2. Orientation Change

Orientation change is calculated by comparing the mean acceleration vectors before and after the impact.

The angle between the two acceleration vectors is calculated using the dot product.

It is used to identify changes in body posture during a fall.

### 3. Gyroscope Peak Magnitude

Gyroscope magnitude is calculated using angular velocity values along the three axes.

G = sqrt(GX² + GY² + GZ²)

The peak gyroscope magnitude around the impact is considered to identify sudden rotational movement.

### 4. Post-Impact Stability

Post-impact stability is calculated using the standard deviation of acceleration magnitude after the impact.

It is used to determine whether the person remains relatively stationary after the fall.

![Improved EMFFD Flowchart](Images/System_Design/Improved_EMFFD_Flowchart.png)

## Threshold Optimization

The threshold values were selected through analysis and evaluation of the motion parameters.

The final threshold values used in the Improved EMFFD hardware implementation are:

| Motion Parameter | Threshold |
|---|---|
| Acceleration Magnitude | >= 1.15 g |
| Orientation Change | >= 40 degrees |
| Gyroscope Peak Magnitude | >= 20 degrees/second |
| Post-Impact Stability | < 0.020 g |

All four conditions must be satisfied for a fall to be detected.

If any one of the conditions is not satisfied, the candidate event is not classified as a fall.

## Improved EMFFD Performance Evaluation

The Improved EMFFD algorithm was evaluated using selected recordings from the SisFall dataset.

Recordings from participants SA01 to SA06 were considered during threshold optimization.

Recordings from participants SA07 to SA23 were used for the final evaluation.

A total of 340 recordings from 17 participants were considered for the final evaluation.

### Evaluation Recordings

| Activity | Number of Recordings |
|---|---:|
| Fall | 255 |
| Normal | 85 |
| Total | 340 |

### Confusion Matrix

| Actual Class | Predicted Fall | Predicted Normal |
|---|---:|---:|
| Fall | 236 | 19 |
| Normal | 0 | 85 |

### Performance Metrics

| Metric | Result |
|---|---:|
| Accuracy | 94.41% |
| Precision | 100% |
| Recall | 92.55% |
| Specificity | 100% |
| F1-Score | 96.13% |

Out of 255 fall recordings, 236 were correctly detected and 19 were missed.

All 85 normal activity recordings were correctly classified. No false positives were observed in the selected evaluation recordings.

The machine learning models and Improved EMFFD algorithm were evaluated using different evaluation sets. Therefore, their results should not be considered a direct comparison on an identical test set.

The reported 94.41% accuracy represents the selected SisFall dataset evaluation and not real-time wearable hardware accuracy.

![Improved EMFFD Performance](Images/Algorithm_Results/Improved_EMFFD_Performance.png)

![Improved EMFFD Confusion Matrix](Images/Algorithm_Results/Improved_EMFFD_Confusion_Matrix.png)

![Fall NoFall Feature Comparison](Images/Algorithm_Results/Fall_NoFall_Feature_Comparison.png)

## Hardware Components

| Component | Purpose |
|---|---|
| ESP32-WROOM-32E | Sensor data processing, fall detection and Wi-Fi communication |
| MPU6050 | Acceleration and angular velocity measurement |
| NEO-6M GPS Module | Outdoor location tracking |
| Rechargeable Battery | Portable power supply |
| Battery Charging Module | Battery charging |
| Voltage Boost Converter | Power supply arrangement |
| Smartphone | Indoor location tracking and mobile hotspot |

## Hardware Implementation

The Improved EMFFD algorithm was implemented on the ESP32 microcontroller using Embedded C/C++.

The MPU6050 continuously measures acceleration and angular velocity along the three axes.

The collected sensor values are converted into physical units and corrected using the calibration offsets.

The processed sensor data is stored in a circular buffer and used to calculate the four Improved EMFFD motion parameters.

![Circuit Diagram](Images/Hardware/Circuit_Diagram.png)

### Hardware Configuration

| Parameter | Configuration |
|---|---|
| Microcontroller | ESP32 |
| Motion Sensor | MPU6050 |
| I2C Address | 0x68 |
| Sampling Frequency | 50 Hz |
| Sampling Interval | 20 ms |
| Accelerometer Range | +/-16 g |
| Gyroscope Range | +/-2000 degrees/second |
| Circular Buffer | 256 samples |
| Serial Baud Rate | 115200 |

### Sensor Calibration Offsets

| Sensor Channel | Offset |
|---|---:|
| AX | -0.17478 |
| AY | 0.02002 |
| AZ | 0.00207 |
| GX | 0.23524 |
| GY | 1.34890 |
| GZ | -0.10280 |

### MPU6050 Interfacing

| MPU6050 Pin | ESP32 Pin |
|---|---|
| VCC | 3.3V |
| GND | GND |
| SDA | GPIO21 |
| SCL | GPIO22 |

The MPU6050 communicates with the ESP32 using I2C communication.

### GPS Interfacing

The NEO-6M GPS module communicates with the ESP32 using UART.

- GPS TX is connected to ESP32 GPIO16.
- GPS baud rate is 9600.
- TinyGPSPlus library is used for processing GPS data.

## System Architecture

```text
               MPU6050 Sensor
                      |
                      v
              ESP32 Controller
                      |
                      v
            Sensor Data Processing
                      |
                      v
            Improved EMFFD Algorithm
                      |
                      v
                Fall Detection
                  /       \
                No         Yes
                |           |
          Continue          v
          Monitoring   Location Selection
                        /           \
                      GPS        Smartphone
                        \           /
                         v         v
                       Available Location
                              |
                              v
                     Wi-Fi / Mobile Hotspot
                              |
                              v
                         Telegram Bot
                              |
                              v
                      Emergency Notification
                          to Caregiver
```

![System Architecture](Images/System_Design/System_Architecture.png)

![Block Diagram](Images/System_Design/Block_Diagram.png)

![System Flowchart](Images/System_Design/System_Flowchart.png)

## Indoor Fall Detection

GPS signals may not be available or reliable in indoor environments.

To obtain indoor location information, a smartphone application was developed using MIT App Inventor.

The application obtains smartphone location information and sends it to the ESP32 through Wi-Fi.

The ESP32 receives the location information using a web server and stores the latest available location.

The received location information includes:

- Latitude
- Longitude
- Location accuracy
- Address, when available

When a fall is detected, the ESP32 retrieves the stored smartphone location and sends an emergency notification through Telegram.

The system distinguishes between recently received location and last known location.

If only the last known location is available, a warning is included in the emergency notification.

If no smartphone location is available, the fall notification can still be sent without location information.

![Mobile App Interface](Images/Real_Time_Outputs/Mobile_App_Interface.png)

![Mobile App Blocks](Images/Real_Time_Outputs/Mobile_App_Blocks.png)

![Indoor Location Output](Images/Real_Time_Outputs/Indoor_Location_Output.png)

![Indoor Telegram Alert](Images/Real_Time_Outputs/Indoor_Telegram_Alert.png)

## Outdoor Fall Detection

The NEO-6M GPS module is used to obtain outdoor location information.

GPS data is continuously received and processed by the ESP32 using the TinyGPSPlus library.

When a fall is detected, the ESP32 checks whether valid and recent GPS coordinates are available.

The latitude and longitude values are included in the Telegram emergency notification along with a Google Maps location link.

If valid GPS coordinates are unavailable, the outdoor program can send a fall notification without GPS location information.

![Outdoor GPS Output](Images/Real_Time_Outputs/Outdoor_GPS_Output.png)

![Outdoor Telegram Alert](Images/Real_Time_Outputs/Outdoor_Telegram_Alert.png)

## Hybrid Indoor and Outdoor Fall Detection

The final integrated prototype combines the indoor smartphone-based location tracking and outdoor GPS-based location tracking implementations.

The location source is automatically selected based on the availability of valid location information.

The location selection follows the following approach:

1. Use valid and recent GPS location when available.
2. Use smartphone location when GPS location is unavailable.
3. Use the last known smartphone location with a warning when applicable.
4. Send a fall notification without location information when neither location source is available.

This approach allows the prototype to provide emergency notifications in both indoor and outdoor environments, depending on location and internet availability.

![Hybrid Location Output](Images/Real_Time_Outputs/Hybrid_Location_Output.png)

## Telegram Emergency Notification

Telegram Bot API is used to send emergency notifications to caregivers.

The ESP32 connects to the internet using Wi-Fi or a smartphone mobile hotspot.

When the Improved EMFFD algorithm detects a fall, the available location information is included in the Telegram notification.

Depending on the available location source, the notification contains:

- Fall detection message.
- Location source.
- Latitude and longitude.
- Location status.
- Address, when available.
- Location accuracy, when available.
- Google Maps location link.

The Google Maps link allows the caregiver to view the available location.

A separate GSM module is not used in the final implementation.

## FreeRTOS and Alert Management

FreeRTOS features were used to manage network communication separately from continuous sensor data processing.

The implementation includes:

- Separate tasks for smartphone location handling and Telegram communication.
- Queue-based transfer of fall alert information.
- Mutex-based protection of shared smartphone location data.
- Wi-Fi reconnection.
- Telegram alert retry mechanism.
- Alert reactivation after a quiet period.

The indoor and outdoor Arduino programs use a 10-second quiet period before allowing another fall alert.

## Prototype Testing

The developed prototype was tested using simulated fall events and normal daily activities.

The testing included:

- MPU6050 sensor calibration.
- Real-time sensor data collection.
- Normal activity monitoring.
- Simulated fall detection.
- Indoor smartphone location reception.
- Outdoor GPS location reception.
- Telegram emergency notifications.
- Google Maps location links.
- Automatic location source selection.
- Battery-powered operation.
- Smartphone locked-screen testing.

During battery-powered testing, the ESP32 connected to the mobile hotspot, detected simulated falls and transmitted Telegram alerts without being connected to a computer.

During initial locked-screen testing, smartphone location was unavailable in one emergency notification.

After reconnecting the application and checking the required settings, smartphone location was successfully received during a subsequent locked-screen test.

Outdoor GPS location and Telegram communication were verified using USB power.

Reliable battery-only outdoor connectivity requires further verification.

![Final Hardware Prototype](Images/Hardware/Final_Hardware_Prototype.png)

![Real Time Fall Detection](Images/Real_Time_Outputs/Real_Time_Fall_Detection.png)

![Fall NoFall Testing](Images/Real_Time_Outputs/Fall_NoFall_Testing.png)

![Integrated System Demonstration](Images/Real_Time_Outputs/Integrated_System_Demonstration.png)

## Technologies and Tools Used

### Programming Languages

- Python
- Embedded C/C++

### Machine Learning and Deep Learning

- K-Nearest Neighbors
- Random Forest
- 1D CNN
- Histogram-Based Gradient Boosting

### Data Processing and Analysis

- Statistical feature extraction
- Data preprocessing
- Feature scaling
- Hyperparameter tuning
- Probability threshold optimization
- Confusion matrix and performance evaluation

### Development Tools

- Google Colab
- Arduino IDE
- PuTTY
- MIT App Inventor

### Hardware and Communication

- ESP32
- MPU6050
- NEO-6M GPS
- I2C
- UART
- Wi-Fi
- FreeRTOS
- Telegram Bot API
- Google Maps

## Repository Files

| File | Description |
|---|---|
| Elderly_Fall_Detection.ipynb | SisFall dataset analysis, preprocessing, machine learning experiments and EMFFD algorithm development |
| MPU6050_Calibrated_Data.ino | Calibrated accelerometer and gyroscope data collection |
| Improved_EMFFD_ESP32_Fall_Detection.ino | Real-time implementation of the Improved EMFFD algorithm |
| Fall_Detection_Indoor_Telegram.ino | Indoor fall detection with smartphone location and Telegram alerts |
| Fall_Detection_GPS_Telegram.ino | Outdoor fall detection with GPS location and Telegram alerts |
| Fall_Detection_Hybrid.ino | Final integrated indoor and outdoor fall detection program |

The Arduino programs are organized under the Hardware directory.

### Repository Structure

```text
.
├── Configuration/
│   └── Experimental/
├── Hardware/
├── Images/
│   ├── Hardware/
│   ├── System_Design/
│   ├── Algorithm_Results/
│   └── Real_Time_Outputs/
├── ML_Experiments/
│   └── Models/
├── Mobile_App/
├── Results/
├── Sensor_Data/
│   └── Processed/
├── Elderly_Fall_Detection.ipynb
└── README.md
```

The repository also contains configuration files, experimental ML models, the MIT App Inventor source, evaluation results and collected sensor data. Some notebook checkpoints and the original SisFall dataset must be obtained separately.

## Running the Project

### Software Implementation

1. Download the SisFall dataset.
2. Open Elderly_Fall_Detection.ipynb using Google Colab.
3. Configure the required dataset and checkpoint paths.
4. Install the required Python libraries.
5. Execute the notebook cells in sequence.
6. Observe the machine learning results and EMFFD performance analysis.

### Hardware Implementation

1. Install Arduino IDE and the ESP32 board package.
2. Install the TinyGPSPlus library for GPS-based implementation.
3. Connect the MPU6050 to the ESP32.
4. Connect the GPS module for outdoor and hybrid implementations.
5. Open the required Arduino program.
6. Configure the Wi-Fi and Telegram credentials locally.
7. Select the ESP32 board and correct COM port.
8. Compile and upload the program.
9. Open Serial Monitor at 115200 baud.
10. Configure the smartphone application for indoor location tracking.
11. Verify the sensor readings and emergency alert functionality.

## Wi-Fi and Telegram Configuration

Personal Wi-Fi credentials, Telegram bot tokens and chat IDs are not included in the Arduino source code shared in this repository.

The following placeholders are used:

```cpp
const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";
const char* botToken = "YOUR_TELEGRAM_BOT_TOKEN";
const char* chatID = "YOUR_TELEGRAM_CHAT_ID";
```

Replace these placeholders with valid credentials in the local Arduino program before uploading it to the ESP32.

Do not publish personal credentials or Telegram bot tokens.

## Project Contributions

The main contributions of this project are:

- Evaluation of multiple machine learning algorithms for fall detection.
- Statistical feature extraction and motion data analysis.
- Collection and analysis of real-time MPU6050 sensor data.
- Analysis of the original EMFFD algorithm and its limitations.
- Development of the Improved EMFFD algorithm using four motion parameters.
- Threshold optimization and dataset-based performance evaluation.
- Real-time implementation of Improved EMFFD on ESP32.
- Indoor smartphone-based location tracking.
- Outdoor GPS-based location tracking.
- Automatic location source selection.
- Telegram emergency alerts with Google Maps integration.
- Development and testing of a portable wearable prototype.

## Limitations

- Telegram emergency notifications depend on Wi-Fi and internet connectivity.
- GPS location depends on satellite signal availability.
- Smartphone location depends on application activity, permissions and network connectivity.
- Continuous smartphone background location updates are not guaranteed.
- Reliable battery-only outdoor connectivity requires further testing.
- Some fall activities were missed during dataset evaluation.
- The current network communication uses prototype-level security configurations.
- Real-time hardware accuracy was not established through a large-scale evaluation.

The system is an academic prototype and is not a certified medical or emergency monitoring device.

## Future Scope

- Further optimization of the Improved EMFFD algorithm.
- Evaluation using larger and more diverse datasets.
- Adaptive threshold selection based on individual movement patterns.
- Improvement of indoor location tracking.
- Integration of GSM or LTE for independent communication.
- Improvement of battery backup and power efficiency.
- Development of a compact PCB and wearable enclosure.
- Improvement of network security.
- Further real-world testing under appropriate safety conditions.

## Sustainable Development Goal

SDG 3 – Good Health and Well-Being

The project aims to support elderly safety by detecting falls and providing emergency notifications to caregivers with available location information.

## References

1. Development of a Low-Cost Fall Detection System for the Elderly with Accurate Detection and Real-Time Alerts, IEEE ICSIMA, 2024.

2. SisFall: A Fall and Movement Dataset.

   https://doi.org/10.3390/s17010198

3. ESP32 Documentation.

   https://docs.espressif.com/

4. Telegram Bot API Documentation.

   https://core.telegram.org/bots/api

5. MIT App Inventor.

   https://appinventor.mit.edu/

## Academic Project

This project was developed as part of the Bachelor of Engineering program in Electronics and Communication Engineering at KLE Technological University, Hubballi.

The project combines machine learning, sensor data analysis, embedded systems, wireless communication and location tracking to address elderly safety.

## Conclusion

The Low-Cost Fall Detection System for Elderly People was developed by combining software-based fall detection analysis and real-time hardware implementation.

Different machine learning algorithms were initially evaluated using the SisFall dataset. Further analysis of the original EMFFD algorithm led to the development of the Improved EMFFD algorithm.

The Improved EMFFD algorithm achieved an accuracy of 94.41%, precision of 100%, recall of 92.55% and F1-score of 96.13% on 340 selected SisFall recordings.

The algorithm was implemented on ESP32 using the MPU6050 sensor and integrated with GPS, smartphone location tracking and Telegram emergency notifications.

The developed prototype demonstrates the feasibility of combining fall detection, hybrid location tracking and emergency notifications using low-cost hardware.
