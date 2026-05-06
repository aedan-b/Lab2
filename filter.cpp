#include "filter.h"

float BufferedFilter::AddReading(const float& newValue)
{
    // SAMPLE_COUNT = 9

    buffer[index++] = newValue;
    if (index >= SAMPLE_COUNT) {
        index = 0; // Wrapping
    }

    /**
     * Leave this line here -- we return the new value for no particular reason,
     * but keep it consistent.
     */
    return newValue;
}

float MovingAverageFilter::CalcFiltered(const float& newValue)
{
    /**
     * TODO: Create your moving average filter. You'll first need to add
     * the value to the buffer (using the function above), then calculate
     * the average of all of the values in the buffer.
     */

    // Updating the buffer
    AddReading(newValue);

    // Output the new average
    float sum = 0.0f;
    for (unsigned char i = 0; i < SAMPLE_COUNT; i++) {
        sum += buffer[i];
    }
    return sum / SAMPLE_COUNT;
}

float MedianFilter::CalcFiltered(const float& newValue)
{
    
    // Updating the buffer
    AddReading(newValue);

    float copyBuffer[SAMPLE_COUNT];
    for (unsigned char i = 0; i < SAMPLE_COUNT; i++) {
        copyBuffer[i] = buffer[i];
    }

    // Sort the buffer (rearraning the values in order)
    for (unsigned char i = 1; i < SAMPLE_COUNT; i++) {
        float key = copyBuffer[i];
        unsigned char j = i;
        while (j > 0 && copyBuffer[j - 1] > key) {
            copyBuffer[j] = copyBuffer[j - 1];
            j--;
        }
        copyBuffer[j] = key;
    }

    // Output the new median
    return copyBuffer[SAMPLE_COUNT / 2];  // SAMPLE_COUNT is 9
}

float LowPassFilter::CalcFiltered(const float& newValue)
{

     // Filter manipulation, taking in the new and previous values
     //y[i] = b*x[i] + (1-b)*y[i-1];
     runningAvg = beta * newValue + (1.0f - beta) * runningAvg;

    return runningAvg;
}
