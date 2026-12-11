
#ifndef FALL_FEATURES_HPP
#define FALL_FEATURES_HPP

#include <cmath>

#define WINDOW_SIZE 256
#define SENSOR_AXES 6
#define FEATURE_COUNT 32

inline void extract_fall_features(
    const float sensor[WINDOW_SIZE][SENSOR_AXES],
    float features[FEATURE_COUNT])
{
    for (int axis = 0; axis < 6; axis++)
    {
        float sum = 0;
        float min_value = sensor[0][axis];
        float max_value = sensor[0][axis];

        for (int i = 0; i < WINDOW_SIZE; i++)
        {
            float value = sensor[i][axis];
            sum += value;

            if (value < min_value)
                min_value = value;

            if (value > max_value)
                max_value = value;
        }

        float mean = sum / WINDOW_SIZE;
        float variance = 0;

        for (int i = 0; i < WINDOW_SIZE; i++)
        {
            float difference = sensor[i][axis] - mean;
            variance += difference * difference;
        }

        features[axis] = mean;
        features[6 + axis] = sqrtf(variance / WINDOW_SIZE);
        features[12 + axis] = min_value;
        features[18 + axis] = max_value;
    }

    float acc_sum = 0, acc_sq_sum = 0, acc_max = 0;
    float gyro_sum = 0, gyro_sq_sum = 0, gyro_max = 0;
    float jerk_sum = 0, jerk_max = 0;

    for (int i = 0; i < WINDOW_SIZE; i++)
    {
        float ax = sensor[i][0];
        float ay = sensor[i][1];
        float az = sensor[i][2];

        float gx = sensor[i][3];
        float gy = sensor[i][4];
        float gz = sensor[i][5];

        float acc = sqrtf(ax*ax + ay*ay + az*az);
        float gyro = sqrtf(gx*gx + gy*gy + gz*gz);

        acc_sum += acc;
        acc_sq_sum += acc * acc;

        gyro_sum += gyro;
        gyro_sq_sum += gyro * gyro;

        if (acc > acc_max)
            acc_max = acc;

        if (gyro > gyro_max)
            gyro_max = gyro;

        if (i > 0)
        {
            float dx = ax - sensor[i-1][0];
            float dy = ay - sensor[i-1][1];
            float dz = az - sensor[i-1][2];

            float jerk = sqrtf(dx*dx + dy*dy + dz*dz);

            jerk_sum += jerk;

            if (jerk > jerk_max)
                jerk_max = jerk;
        }
    }

    float acc_mean = acc_sum / WINDOW_SIZE;
    float gyro_mean = gyro_sum / WINDOW_SIZE;

    features[24] = acc_mean;
    features[25] = sqrtf(fmaxf(
        0.0f, acc_sq_sum / WINDOW_SIZE - acc_mean * acc_mean));
    features[26] = acc_max;

    features[27] = gyro_mean;
    features[28] = sqrtf(fmaxf(
        0.0f, gyro_sq_sum / WINDOW_SIZE - gyro_mean * gyro_mean));
    features[29] = gyro_max;

    features[30] = jerk_sum / (WINDOW_SIZE - 1);
    features[31] = jerk_max;
}

#endif
