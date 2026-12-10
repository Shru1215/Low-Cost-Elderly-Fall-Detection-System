# Low-Cost Fall Detection System for Elderly People

## 1. Project Overview

This project focuses on developing a low-cost wearable fall detection system for elderly people, especially those living alone. The main aim is to detect falls automatically and send emergency notifications with location information to caregivers.

Initially, different machine learning and deep learning algorithms were implemented and evaluated using the SisFall dataset. Based on the analysis of their performance and limitations, a customized fall detection algorithm called EMFFD was developed and further modified to obtain the Improved EMFFD algorithm.

The Improved EMFFD algorithm was implemented on an ESP32 microcontroller using an MPU6050 motion sensor for real-time fall detection.

Real-time sensor data was collected using Arduino IDE, PuTTY and Python-based serial data collection. The collected data was analysed to understand the differences between fall and normal activity patterns.

The system also includes hybrid location tracking using a NEO-6M GPS module and a smartphone application developed using MIT App Inventor. Emergency alerts are sent through Telegram along with available location information and Google Maps links.

The project combines machine learning, deep learning, statistical analysis, custom algorithm development, embedded systems, IoT, sensor interfacing and wireless communication.

## 2. Problem Statement

Elderly people are at a higher risk of injuries due to falls. When a person falls while alone, immediate medical assistance may not be available.

Detecting falls accurately is challenging because normal activities such as walking, sitting, standing and bending may produce sensor readings similar to actual falls.

Existing fall detection systems also face challenges such as false alarms, missed falls, high cost and limitations in indoor location tracking.

Therefore, a low-cost wearable system is required to distinguish falls from normal activities and automatically notify caregivers with location information.

## 3. Project Objectives

- Analyse fall and normal activity patterns using the SisFall dataset.
- Perform data preprocessing, windowing and statistical feature extraction.
- Implement and evaluate machine learning and deep learning algorithms.
- Analyse model performance using different evaluation metrics.
- Perform hyperparameter tuning and probability threshold optimization.
- Develop a customized EMFFD fall detection algorithm.
- Improve the EMFFD algorithm using four motion parameters.
- Perform statistical analysis of fall and normal activity recordings.
- Collect real-time sensor data using ESP32, MPU6050 and PuTTY.
- Compare real-time sensor readings with dataset recordings.
- Implement the Improved EMFFD algorithm on ESP32.
- Develop indoor and outdoor location tracking.
- Send emergency notifications through Telegram.
- Develop a portable, rechargeable and low-cost wearable prototype.

## 4. Dataset

The SisFall dataset was used for machine learning model training, validation, testing and custom algorithm development.

The dataset contains accelerometer and gyroscope recordings of different fall activities and normal daily activities.

| Parameter | Description |
|---|---|
| Dataset | SisFall |
| Total participants | 38 |
| Total recordings | 4,505 |
| Fall recordings | 1,798 |
| Normal activity recordings | 2,707 |
| Original sampling frequency | 200 Hz |
| Selected sensor channels | 6 |
| Classification type | Binary classification |

### Selected Sensor Channels

- AX - Acceleration along the X-axis
- AY - Acceleration along the Y-axis
- AZ - Acceleration along the Z-axis
- GX - Angular velocity along the X-axis
- GY - Angular velocity along the Y-axis
- GZ - Angular velocity along the Z-axis

### Activity Classification

- Class 0: No-Fall
- Class 1: Fall

## 5. Software Methodology

The software implementation was carried out using Python in Google Colab.

The main stages of software implementation were:

1. Dataset collection and loading.
2. Dataset organization.
3. Sensor channel selection.
4. Fall and No-Fall activity labelling.
5. Class distribution analysis.
6. Participant-based dataset splitting.
7. Data preprocessing.
8. Windowing and segmentation.
9. Statistical feature extraction.
10. Feature normalization.
11. Machine learning model training.
12. Deep learning model training.
13. Model performance evaluation.
14. Hyperparameter tuning.
15. Additional feature extraction.
16. Probability threshold optimization.
17. Real-time sensor data collection and analysis.
18. Development of the original EMFFD algorithm.
19. Statistical analysis of motion parameters.
20. Development of the Improved EMFFD algorithm.
21. Threshold optimization.
22. Participant-based algorithm evaluation.
23. Real-time hardware implementation.

## 6. Participant-Based Dataset Splitting

The dataset was divided into training, validation and testing sets based on individual participants.

| Dataset | Number of Participants |
|---|---:|
| Training | 22 |
| Validation | 8 |
| Testing | 8 |
| Total | 38 |

Participant-based splitting was used to avoid data leakage between training, validation and testing datasets.

This approach helps evaluate model performance on participants who were not included during training.

## 7. Windowing and Segmentation

The sensor recordings have different lengths. Therefore, the recordings were divided into overlapping windows to provide uniform input for machine learning models.

| Parameter | Value |
|---|---|
| Window size | 256 samples |
| Overlap | 50% |
| Step size | 128 samples |
| Number of sensor channels | 6 |
| Window shape | (256, 6) |

Overlapping windows help retain important motion information between consecutive segments.

## 8. Statistical Feature Extraction

Statistical features were extracted from each sensor channel to represent different motion characteristics.

The initial statistical features included:

- Mean
- Standard deviation
- Minimum
- Maximum

Four statistical features were extracted from each of the six sensor channels.

Total initial features:

    6 sensor channels × 4 statistical features = 24 features

Additional motion-related features were explored during further experiments, increasing the number of input features to 32.

Feature normalization was performed to maintain consistency between features having different numerical ranges.

## 9. Feature Checkpoints and Model Verification

Feature checkpoint files were used during the machine learning experiments to store and reuse extracted features.

Both 24-feature and 32-feature representations were evaluated.

During real-time sensor prediction experiments, differences between the extracted features and the features expected by the trained model were identified.

The following parameters were checked:

- Number of input features.
- Feature order.
- Feature dimensions.
- Scaler mean values.
- Scaler standard deviation values.
- Compatibility between the trained model and feature extraction process.

These checks helped identify feature and scaler compatibility issues during hardware data prediction.

## 10. Machine Learning and Deep Learning Algorithms

### K-Nearest Neighbors (KNN)

KNN classifies sensor data based on the similarity between the input features and neighbouring training samples.

### Random Forest (RF)

Random Forest combines multiple decision trees to classify fall and normal activity patterns.

### One-Dimensional Convolutional Neural Network (1D CNN)

1D CNN learns motion patterns directly from sequential sensor data using convolutional layers.

### Histogram-Based Gradient Boosting (HGB)

Histogram-Based Gradient Boosting was evaluated using additional extracted features and probability threshold optimization to improve fall detection performance.

## 11. Model Evaluation Metrics

The algorithms were evaluated using the following metrics:

- Accuracy
- Precision
- Recall
- F1-score
- Specificity
- Confusion matrix

Recall was considered important because missed falls may result in delayed emergency assistance.

Precision and specificity were considered to reduce unnecessary emergency alerts caused by false fall detection.

## 12. Initial Machine Learning Results

| Algorithm | Accuracy | Precision | Recall | F1-Score |
|---|---:|---:|---:|---:|
| KNN | 73.46% | 64.49% | 60.91% | 62.65% |
| Random Forest | 79.18% | 76.14% | 62.67% | 68.75% |
| 1D CNN | 78.47% | 74.70% | 62.10% | 67.82% |

Random Forest achieved the highest accuracy in this initial model comparison.

However, missed falls and false classifications were observed.

Further experiments were performed using additional features, hyperparameter tuning and probability threshold optimization.

## 13. Histogram-Based Gradient Boosting Optimization

Histogram-Based Gradient Boosting was evaluated using 32 input features.

Different probability thresholds were analysed to improve fall detection recall.

A probability threshold of 0.30 was selected for the final HGB evaluation.

### Final HGB Test Results

| Parameter | Value |
|---|---:|
| Input features | 32 |
| Probability threshold | 0.30 |
| Total test windows | 11,186 |
| Accuracy | 82.98% |
| Precision | 67.33% |
| Recall | 81.42% |
| F1-score | 73.71% |

### HGB Confusion Matrix

| Parameter | Count |
|---|---:|
| True Positives | 2,669 |
| True Negatives | 6,613 |
| False Positives | 1,295 |
| False Negatives | 609 |

Although HGB improved fall detection recall, false alarms and missed falls were still observed.

These observations motivated further investigation of motion-based fall detection conditions.

## 14. Need for a Custom Fall Detection Algorithm

Machine learning algorithms can identify different motion patterns, but their computational requirements and feature compatibility must be considered during real-time embedded implementation.

Normal activities may also produce sudden acceleration changes similar to falls.

Instead of depending only on a trained classification model or a single acceleration threshold, multiple motion parameters were analysed to develop a lightweight threshold-based fall detection algorithm.

The main reasons for developing a custom algorithm were:

- Reduce false alarms.
- Identify important fall-related motion characteristics.
- Consider both linear and rotational movements.
- Reduce computational requirements.
- Support continuous monitoring on ESP32.
- Enable low-cost wearable implementation.

## 15. Original EMFFD Algorithm

The original EMFFD algorithm was developed using three-axis acceleration readings.

The algorithm considers three main motion parameters:

- Peak acceleration magnitude.
- Orientation change.
- Post-event stability.

The original algorithm maintains 256 pre-event samples and collects 512 post-event samples.

Two decision paths were developed using different threshold combinations.

| Motion Parameter | Path 1 | Path 2 |
|---|---|---|
| Peak acceleration | > 600 | > 1000 |
| Orientation change | > 45 degrees | > 35 degrees |
| Post-event standard deviation | Not considered | < 5 |

The final decision was obtained using OR-based logic.

A possible fall was detected when either of the two decision paths was satisfied.

The threshold values were based on the original dataset representation before physical-unit conversion.

### Original EMFFD Performance

The original EMFFD algorithm was evaluated using all 4,505 SisFall recordings.

| Parameter | Value |
|---|---:|
| Total recordings | 4,505 |
| Fall recordings | 1,798 |
| No-Fall recordings | 2,707 |
| True Positives | 1,651 |
| True Negatives | 2,645 |
| False Positives | 62 |
| False Negatives | 147 |
| Accuracy | 95.36% |
| Precision | 96.38% |
| Recall | 91.82% |
| Specificity | 97.71% |
| F1-score | 94.05% |

Participant-based evaluation was also performed.

The original algorithm achieved a test accuracy of 96.30% and recall of 91.61%.

Although the original EMFFD algorithm achieved good performance, false alarms and missed falls were observed.

These limitations motivated the development of the Improved EMFFD algorithm.

## 16. Proposed Improved EMFFD Algorithm

The Improved EMFFD algorithm was developed by modifying the original EMFFD algorithm.

The major improvements include:

- Inclusion of gyroscope readings.
- Use of six-axis motion sensor data.
- Conversion of raw sensor readings into physical units.
- Resampling of sensor data to match hardware sampling frequency.
- Statistical analysis of four motion parameters.
- Optimization of threshold values.
- Replacement of OR-based logic with AND-based logic.
- Implementation suitable for real-time ESP32 operation.

The Improved EMFFD algorithm is a customized threshold-based fall detection algorithm developed as part of this project.

Unlike KNN, Random Forest, 1D CNN and HGB, it is not a ready-made classification algorithm provided by a machine learning library.

The mathematical operations used in the algorithm are existing mathematical methods, while the selection of motion parameters, threshold combinations and decision logic form the customized algorithm.

## 17. Four Motion Parameters of Improved EMFFD

### 17.1 Acceleration Magnitude

Acceleration magnitude represents the combined acceleration measured along the X, Y and Z axes.

Formula:

    A = sqrt(AX² + AY² + AZ²)

Peak acceleration magnitude helps identify sudden body movement or impact during a possible fall.

### 17.2 Orientation Change

Orientation change represents the difference in body orientation before and after a possible fall.

The angle between acceleration vectors is calculated using the dot product.

Formula:

    O = cos⁻¹((V1 · V2) / (|V1| × |V2|))

Where:

- V1 represents the acceleration vector before the event.
- V2 represents the acceleration vector after the event.

The calculated angle is expressed in degrees.

A significant orientation change helps distinguish falls from some normal activities.

### 17.3 Gyroscope Peak Magnitude

Gyroscope magnitude represents the combined angular velocity measured along the X, Y and Z axes.

Formula:

    G = sqrt(GX² + GY² + GZ²)

The peak gyroscope magnitude helps identify sudden rotational movement during a possible fall.

### 17.4 Post-Impact Stability

Post-impact stability is calculated using the standard deviation of acceleration magnitude after the impact.

A lower standard deviation indicates reduced body movement after the event.

This parameter helps distinguish possible falls from activities involving continuous movement.

## 18. Statistical Analysis of Fall and No-Fall Parameters

The four motion parameters were analysed separately for fall and normal activity recordings.

The analysis focused on:

- Peak acceleration magnitude.
- Orientation change.
- Peak gyroscope magnitude.
- Post-impact stability.

Statistical measures and graphical representations were used to study the distribution and variation of these parameters.

Fall and No-Fall values were compared to understand the differences between their motion characteristics.

Different threshold combinations were evaluated by observing false positives, false negatives and correctly classified recordings.

The analysis supported the selection of suitable threshold conditions for the Improved EMFFD algorithm.

## 19. Sensor Unit Conversion and Resampling

The original SisFall dataset was recorded at 200 Hz.

For consistency with the hardware implementation, the sensor recordings used for Improved EMFFD evaluation were resampled to 50 Hz.

| Parameter | Value |
|---|---|
| Original sampling frequency | 200 Hz |
| Target sampling frequency | 50 Hz |
| Resampling factor | 4 |
| Hardware sampling interval | 20 ms |

The raw sensor readings were converted into physical units.

- Acceleration is represented in g.
- Angular velocity is represented in degrees per second.

The hardware sensor configuration used the following measurement ranges:

| Parameter | Value |
|---|---|
| Accelerometer range | ±16 g |
| Gyroscope range | ±2000 degrees/s |
| Accelerometer sensitivity | 2048 LSB/g |
| Gyroscope sensitivity | 16.4 LSB/(degrees/s) |

Dataset sensor conversion and hardware sensor conversion were considered separately to maintain consistency between their physical units.

## 20. Threshold Selection and Optimization

Recordings from participants SA01 to SA06 were used during threshold optimization.

Different threshold combinations were evaluated using the four motion parameters.

### Final Improved EMFFD Thresholds

| Motion Parameter | Threshold | Decision Condition |
|---|---:|---|
| Acceleration magnitude | 1.15 g | A >= 1.15 g |
| Orientation change | 40 degrees | O >= 40 degrees |
| Gyroscope peak magnitude | 20 degrees/s | G >= 20 degrees/s |
| Post-impact stability | 0.020 g | S < 0.020 g |

## 21. Improved EMFFD Decision Logic

The Improved EMFFD algorithm uses AND-based decision logic.

A fall is detected only when all four threshold conditions are satisfied.

    IF acceleration magnitude >= 1.15 g
    AND orientation change >= 40 degrees
    AND gyroscope peak magnitude >= 20 degrees/s
    AND post-impact stability < 0.020 g

        Fall Detected

    ELSE

        No-Fall

The system continues monitoring when the required conditions are not satisfied.

A cooldown and reactivation mechanism is used to prevent repeated emergency notifications for the same fall event.

## 22. Improved EMFFD Algorithm Evaluation

The Improved EMFFD algorithm was evaluated using selected recordings from participants SA07 to SA23.

A total of 17 participants were considered.

For each participant:

- 15 fall recordings.
- 5 normal activity recordings.

### Participant-Based Evaluation

| Parameter | SA07-SA15 | SA16-SA23 | Overall |
|---|---:|---:|---:|
| Participants | 9 | 8 | 17 |
| Fall recordings | 135 | 120 | 255 |
| No-Fall recordings | 45 | 40 | 85 |
| Total recordings | 180 | 160 | 340 |
| True Positives | 126 | 110 | 236 |
| True Negatives | 45 | 40 | 85 |
| False Positives | 0 | 0 | 0 |
| False Negatives | 9 | 10 | 19 |
| Accuracy | 95.00% | 93.75% | 94.41% |
| Precision | 100% | 100% | 100% |
| Recall | 93.33% | 91.67% | 92.55% |
| Specificity | 100% | 100% | 100% |
| F1-score | 96.55% | 95.65% | 96.13% |

### Final Improved EMFFD Performance

| Performance Metric | Value |
|---|---:|
| Accuracy | 94.41% |
| Precision | 100% |
| Recall | 92.55% |
| Specificity | 100% |
| F1-score | 96.13% |

Out of 255 selected fall recordings, 236 falls were correctly detected and 19 falls were missed.

All 85 selected normal activity recordings were correctly classified.

No false alarms were observed among the selected normal activity recordings.

The original EMFFD and Improved EMFFD algorithms were evaluated on different sets of recordings. Therefore, their overall accuracy values cannot be directly compared.

These results represent dataset-based evaluation and not real-time hardware or clinical accuracy.

## 23. Hardware Components

| Component | Purpose |
|---|---|
| ESP32-WROOM-32E | Sensor processing, fall detection and wireless communication |
| MPU6050 | Three-axis acceleration and gyroscope measurements |
| NEO-6M GPS Module | GPS-based location tracking |
| Rechargeable Li-Po Battery | Portable power supply |
| TP4056 Charging Module | Battery charging |
| Voltage Boost Converter | Power supply voltage conversion |
| ON/OFF Switch | Power control |
| Smartphone | Location tracking and internet connectivity |
| Connecting Wires | Hardware interfacing |

## 24. MPU6050 Sensor Interfacing

The MPU6050 sensor was interfaced with the ESP32 using the I2C communication protocol.

### I2C Connections

| MPU6050 Pin | ESP32 Pin |
|---|---|
| VCC | 3.3V |
| GND | GND |
| SDA | GPIO21 |
| SCL | GPIO22 |

The sensor continuously collects acceleration and gyroscope readings along three axes.

The temperature channel was not considered for fall detection.

The final hardware implementation uses a sampling frequency of 50 Hz, corresponding to a sampling interval of 20 ms.

## 25. Sensor Calibration

Sensor calibration was performed to reduce measurement offsets and improve the consistency of real-time sensor readings.

The accelerometer and gyroscope readings were collected and analysed to determine the calibration offsets.

### Calibration Offset Values

| Sensor Axis | Calibration Offset | Unit |
|---|---:|---|
| AX | -0.17478 | g |
| AY | 0.02002 | g |
| AZ | 0.00207 | g |
| GX | 0.23524 | degrees/s |
| GY | 1.34890 | degrees/s |
| GZ | -0.10280 | degrees/s |

The calculated offsets were applied during real-time sensor data collection and fall detection.

## 26. Real-Time Sensor Data Collection

Real-time sensor data was collected using ESP32 and MPU6050.

The sensor was positioned around the waist during motion data collection.

The ESP32 continuously collected six-axis sensor readings and transmitted them through serial communication.

Arduino IDE Serial Monitor was initially used to observe and verify the sensor readings.

A Python-based serial data collection program was also used to automatically collect and store sensor readings in CSV format.

### Initial CSV Data Collection

| Parameter | Value |
|---|---|
| File name | esp32_sensor_data.csv |
| Number of samples | 256 |
| Number of sensor channels | 6 |
| Data shape | (256, 6) |
| Serial baud rate | 115200 |
| File format | CSV |

The data collection program was corrected to ensure that exactly 256 valid sensor readings were stored.

### Sensor Data Format

    AX, AY, AZ, GX, GY, GZ

The collected CSV file was used for further data analysis and machine learning prediction experiments.

## 27. Real-Time Data Collection and Monitoring Using PuTTY

PuTTY was used as a terminal application during hardware development, sensor data collection and testing.

It was used to observe and log the sensor readings transmitted by the ESP32.

PuTTY supported both development-stage serial monitoring and wireless monitoring during prototype testing.

The main purposes of using PuTTY were:

- Observe real-time sensor readings.
- Record acceleration and gyroscope data.
- Collect sensor readings for CSV-based analysis.
- Monitor calculated motion parameters.
- Observe Fall and No-Fall classification results.
- Support hardware debugging.
- Monitor wireless prototype operation.

PuTTY was used during development and testing. It is not required for standalone fall detection operation.

## 28. Normal Activity Data Collection

Real-time sensor readings were collected for different normal daily activities.

The collected activity files included:

| Activity | CSV File | Recorded Samples |
|---|---|---:|
| Sitting and standing | sit_stand.csv | 1,541 |
| Bending | bending.csv | 1,542 |
| Walking | walking.csv | 1,042 |

The collected activity data was checked for missing values and consistency.

These recordings were used to study normal movement patterns and compare them with fall-related motion characteristics.

## 29. Comparison of SisFall and Real-Time Sensor Data

The sensor readings collected from ESP32 were compared with the SisFall dataset.

The comparison included:

- Sensor data dimensions.
- Acceleration values.
- Gyroscope values.
- Sampling frequency.
- Sensor measurement units.
- Statistical features.
- Motion parameter distributions.
- Fall and No-Fall characteristics.

Differences in sensor representation and feature scaling were investigated during the experiments.

The comparison helped identify the importance of physical-unit conversion, sensor calibration and consistent sampling frequency.

## 30. Improved EMFFD Implementation on ESP32

The Improved EMFFD algorithm was implemented using C/C++ in Arduino IDE.

The main implementation steps are:

1. Initialize the ESP32 and MPU6050 sensor.
2. Configure the accelerometer and gyroscope.
3. Set the sampling frequency to 50 Hz.
4. Collect six-axis sensor readings.
5. Convert raw readings into physical units.
6. Apply sensor calibration offsets.
7. Store readings in a circular buffer of 256 samples.
8. Calculate acceleration magnitude.
9. Calculate orientation change.
10. Calculate gyroscope peak magnitude.
11. Calculate post-impact stability.
12. Compare the calculated values with the optimized thresholds.
13. Apply AND-based decision logic.
14. Classify the activity as Fall or No-Fall.
15. Initiate the emergency alert process when a fall is detected.
16. Prevent repeated alerts for the same event.
17. Continue monitoring.

The calculated motion parameters and fall detection status were monitored using Arduino IDE Serial Monitor and PuTTY.

The Improved EMFFD algorithm runs directly on ESP32 without requiring an external computer for fall detection.

## 31. Indoor Fall Detection and Telegram Alerts

The indoor implementation was developed to detect falls and send emergency notifications through Wi-Fi.

A smartphone mobile hotspot provides internet connectivity to the ESP32.

Since GPS signals may be weak or unavailable inside buildings, smartphone-based location tracking was used as an alternative.

When a fall is detected:

1. The ESP32 identifies the fall event.
2. Available smartphone location information is obtained.
3. A Google Maps link is generated when coordinates are available.
4. An emergency message is sent through Telegram.

This approach supports indoor fall detection and emergency notifications without using a separate GSM module.

## 32. Outdoor Fall Detection Using GPS

The outdoor implementation uses the NEO-6M GPS module to obtain location information.

The GPS module communicates with the ESP32 through UART.

The module provides latitude and longitude coordinates when valid satellite signals are available.

When a fall is detected:

1. The ESP32 identifies the fall event.
2. Available GPS location information is checked.
3. Valid coordinates are used to generate a Google Maps link.
4. The emergency alert is sent through Telegram using Wi-Fi connectivity.

The caregiver can open the Google Maps link to identify the reported location of the elderly person.

## 33. Smartphone Application Using MIT App Inventor

A smartphone application was developed using MIT App Inventor to support location tracking.

The application obtains the smartphone's location information and communicates it to the ESP32.

The main functions of the application are:

- Obtain latitude and longitude information.
- Transfer location coordinates to the ESP32.
- Provide an alternative location source when GPS is unavailable.
- Support indoor location-based emergency alerts.

The smartphone also provides internet connectivity through a mobile hotspot.

## 34. Hybrid Location Tracking

The indoor and outdoor implementations were combined to develop a hybrid location tracking mechanism.

The system uses two location sources:

- NEO-6M GPS module.
- Smartphone-based location tracking.

The hybrid system automatically selects available and suitable location information.

### Automatic Location Selection

1. Check whether valid and recent GPS location information is available.
2. Use GPS location when the required conditions are satisfied.
3. Otherwise, check for smartphone location information.
4. Use smartphone location when available.
5. Identify previously received smartphone coordinates as the last known location when applicable.
6. Send an emergency notification without location information if neither location source is available.

This mechanism helps overcome the limitations of depending only on GPS-based location tracking.

## 35. Telegram Emergency Alert System

A Telegram bot was used to send emergency notifications to caregivers.

The ESP32 uses Wi-Fi or a smartphone mobile hotspot to connect to the internet.

The emergency notification includes:

- Fall detection information.
- Available latitude and longitude coordinates.
- Location source information.
- Google Maps link when location information is available.

The caregiver can open the Google Maps link to identify the reported location of the elderly person.

The system uses Wi-Fi-based communication instead of a GSM module.

## 36. FreeRTOS and Wireless Communication

FreeRTOS was used during the integrated ESP32 implementation to support the management of real-time processing and communication operations.

The implementation considered continuous sensor monitoring along with wireless communication and emergency notification handling.

Wi-Fi reconnection and alert retry mechanisms were included during communication experiments to handle temporary connectivity problems.

Cooldown and reactivation mechanisms were used to reduce repeated alerts for the same fall event.

## 37. Battery and Power Supply

A rechargeable battery and power supply circuit were used to support portable operation.

The power supply section includes:

- Rechargeable Li-Po battery.
- TP4056 charging module.
- Voltage boost converter.
- ON/OFF switch.

The charging module supports battery charging.

The voltage boost converter provides the required supply voltage for the hardware.

The battery-powered prototype was tested during indoor wireless operation without a permanent USB connection.

## 38. Complete System Workflow

### Software Implementation

    SisFall Dataset
           |
           v
    Data Preprocessing
           |
           v
    Participant-Based Splitting
           |
           v
    Windowing and Segmentation
           |
           v
    Statistical Feature Extraction
           |
           v
    ML and DL Model Evaluation
           |
           v
    Hyperparameter and Threshold Optimization
           |
           v
    Original EMFFD Algorithm
           |
           v
    Statistical Motion Parameter Analysis
           |
           v
    Improved EMFFD Algorithm
           |
           v
    Participant-Based Evaluation

### Hardware Implementation

    MPU6050 Motion Sensor
           |
           v
    ESP32 Microcontroller
           |
           v
    Sensor Calibration
           |
           v
    Six-Axis Sensor Data Collection
           |
           v
    Four Motion Parameter Calculation
           |
           v
    Improved EMFFD Algorithm
           |
           v
       Fall Detected?
        /         \
       No         Yes
       |           |
    Continue    Location Selection
    Monitoring     |
                   v
            GPS / Smartphone
                   |
                   v
            Wi-Fi Communication
                   |
                   v
             Telegram Alert
                   |
                   v
            Google Maps Link
                   |
                   v
                Caregiver

## 39. Hardware Testing and Validation

The prototype was tested using normal daily activities and simulated fall conditions.

The testing included:

- Walking.
- Sitting and standing.
- Bending.
- Simulated falls.
- Sensor calibration.
- Real-time sensor data collection.
- CSV data verification.
- PuTTY-based monitoring.
- Statistical motion parameter analysis.
- Fall and No-Fall classification.
- Indoor smartphone location tracking.
- Outdoor GPS location tracking.
- Automatic location source selection.
- Wi-Fi communication.
- Telegram emergency notifications.
- Google Maps link verification.
- Wireless monitoring.
- Battery-powered indoor operation.
- Smartphone locked-screen location testing.

The prototype demonstrated fall detection, location selection and emergency notification functionality during simulated tests.

## 40. Technologies Used

### Programming Languages

- Python
- C/C++ (Arduino)

### Machine Learning and Deep Learning

- K-Nearest Neighbors
- Random Forest
- 1D CNN
- Histogram-Based Gradient Boosting

### Python Libraries

- NumPy
- Pandas
- Scikit-learn
- TensorFlow / Keras
- Matplotlib
- PySerial

### Software and Development Tools

- Google Colab - Dataset analysis, model training and algorithm development.
- Arduino IDE - ESP32 programming and hardware testing.
- PuTTY - Serial data logging and wireless monitoring.
- MIT App Inventor - Smartphone location tracking application.
- Telegram Bot API - Emergency notification system.
- Google Maps - Location visualization.
- FreeRTOS - Real-time task management on ESP32.
- GitHub - Source code management and project documentation.

### Communication Protocols

- I2C - MPU6050 sensor interfacing.
- UART - GPS and serial communication.
- Wi-Fi - Smartphone communication and Telegram alerts.

## 41. Major Project Contributions

- Implementation and evaluation of machine learning and deep learning algorithms.
- Participant-based dataset splitting.
- Statistical feature extraction.
- Evaluation of 24-feature and 32-feature representations.
- Hyperparameter tuning and probability threshold optimization.
- Model and scaler compatibility verification.
- Development of the original EMFFD algorithm.
- Development of the Improved EMFFD algorithm.
- Statistical analysis of four motion parameters.
- Sensor unit conversion and resampling.
- Threshold selection and optimization.
- Real-time sensor calibration.
- Python-based CSV data collection.
- PuTTY-based sensor monitoring and data logging.
- Normal activity data collection.
- Comparison of SisFall and real-time sensor readings.
- Real-time fall detection using ESP32 and MPU6050.
- Indoor smartphone-based location tracking.
- Outdoor GPS-based location tracking.
- Smartphone application development using MIT App Inventor.
- Automatic hybrid location source selection.
- Telegram and Google Maps integration.
- FreeRTOS-based implementation experiments.
- Development of a portable and rechargeable wearable prototype.

## 42. Repository Structure

### Currently Uploaded Files

    Low-Cost-Elderly-Fall-Detection-System/
    |
    |-- README.md
    |
    |-- Elderly_Fall_Detection.ipynb
    |
    |-- Hardware/
        |
        |-- MPU6050_Calibrated_Data/
        |   |-- MPU6050_Calibrated_Data.ino
        |
        |-- Improved_EMFFD_ESP32_Fall_Detection/
            |-- Improved_EMFFD_ESP32_Fall_Detection.ino

### File Description

- README.md: Complete project documentation.

- Elderly_Fall_Detection.ipynb: Dataset preprocessing, feature extraction, statistical analysis, machine learning model evaluation and EMFFD algorithm development.

- MPU6050_Calibrated_Data.ino: Sensor calibration and real-time motion data collection.

- Improved_EMFFD_ESP32_Fall_Detection.ino: ESP32-based Improved EMFFD fall detection implementation.

### Additional Implementation Programs

The following programs were developed for the location tracking and emergency alert stages:

- Fall_Detection_Indoor_Telegram.ino
- Fall_Detection_GPS_Telegram.ino
- Fall_Detection_Hybrid.ino

The hybrid program represents the integrated fall detection, location selection and Telegram notification implementation.

These additional programs are pending upload to this repository.

## 43. Project Limitations

- The Improved EMFFD algorithm was evaluated on selected SisFall recordings.
- The reported dataset accuracy does not represent clinical or real-time hardware accuracy.
- Some actual falls were missed during dataset evaluation.
- Telegram alerts depend on Wi-Fi or mobile hotspot connectivity.
- GPS signals may be weak or unavailable indoors.
- Continuous smartphone background location updates are not guaranteed.
- Smartphone location was received during a locked-screen test, but further testing is required.
- Outdoor GPS and Telegram functionality were verified using USB power.
- Reliable battery-only outdoor connectivity requires further testing.
- The prototype requires further real-life testing before practical or medical use.

## 44. Future Scope

- Evaluate the algorithm using larger and more diverse datasets.
- Improve fall detection recall and reduce missed falls.
- Develop adaptive thresholds based on individual movement patterns.
- Integrate GSM or LTE for independent internet connectivity.
- Improve indoor location tracking using BLE or UWB.
- Improve smartphone background location updates.
- Optimize battery consumption.
- Develop a compact PCB.
- Develop a protective and comfortable wearable enclosure.
- Integrate additional health monitoring sensors.
- Include an emergency cancellation button.
- Conduct further real-life testing with appropriate safety measures.

## 45. Sustainable Development Goal

This project supports United Nations Sustainable Development Goal 3 (SDG 3): Good Health and Well-Being.

The main aim is to improve elderly safety by detecting falls and providing timely emergency notifications to caregivers.

## 46. Reference Paper

Development of a Low-Cost Fall Detection System for the Elderly with Accurate Detection and Real-Time Alerts.

IEEE International Conference on Smart Instrumentation, Measurement and Applications (ICSIMA), 2024.

The reference paper was studied to understand existing low-cost fall detection approaches, sensor-based motion analysis and emergency alert mechanisms.

## 47. Conclusion

A low-cost wearable fall detection prototype was developed using ESP32 and MPU6050.

Different machine learning and deep learning algorithms were implemented and evaluated using the SisFall dataset.

Based on the analysis of model performance and motion characteristics, the original EMFFD algorithm was developed and further modified to obtain the Improved EMFFD algorithm.

The Improved EMFFD algorithm considers acceleration magnitude, orientation change, gyroscope peak magnitude and post-impact stability.

The algorithm achieved 94.41% accuracy, 100% precision, 92.55% recall and 96.13% F1-score on 340 selected SisFall recordings.

Real-time sensor data was collected using Arduino IDE, PuTTY and Python-based CSV data collection.

The Improved EMFFD algorithm was implemented directly on the ESP32 for real-time fall detection.

The prototype combines fall detection, hybrid GPS and smartphone location tracking, Telegram emergency alerts and rechargeable battery operation.

The project demonstrates the application of machine learning, custom algorithm development, embedded systems and IoT to support elderly safety.

## 48. Academic Project Details

- Project: Senior Design Project (SDP)
- Semester: VII
- Academic Year: 2026-27
- School of Electronics and Communication Engineering
- KLE Technological University, Hubballi
- Project Guide: Dr. Tanuja R Patil

## 49. Team Members

- Shrushti T
- Sanmita D
- Shaheen H
- Srusti B
