#include "tinyml.h"

// Globals, for the convenience of one-shot setup.
namespace
{
    tflite::ErrorReporter *error_reporter = nullptr;
    const tflite::Model *model = nullptr;
    tflite::MicroInterpreter *interpreter = nullptr;
    TfLiteTensor *input = nullptr;
    TfLiteTensor *output = nullptr;
    constexpr int kTensorArenaSize = 8 * 1024; // Adjust size based on your model
    uint8_t tensor_arena[kTensorArenaSize];
} // namespace

void setupTinyML()
{
    Serial.println("TensorFlow Lite Init....");
    static tflite::MicroErrorReporter micro_error_reporter;
    error_reporter = &micro_error_reporter;

    model = tflite::GetModel(dht_anomaly_model_tflite); // g_model_data is from model_data.h
    if (model->version() != TFLITE_SCHEMA_VERSION)
    {
        error_reporter->Report("Model provided is schema version %d, not equal to supported version %d.",
                               model->version(), TFLITE_SCHEMA_VERSION);
        return;
    }

    static tflite::AllOpsResolver resolver;
    static tflite::MicroInterpreter static_interpreter(
        model, resolver, tensor_arena, kTensorArenaSize, error_reporter);
    interpreter = &static_interpreter;

    TfLiteStatus allocate_status = interpreter->AllocateTensors();
    if (allocate_status != kTfLiteOk)
    {
        error_reporter->Report("AllocateTensors() failed");
        return;
    }

    input = interpreter->input(0);
    output = interpreter->output(0);

    Serial.println("TensorFlow Lite Micro initialized on ESP32.");
}

void tiny_ml_task(void *pvParameters)
{

    Serial.println("TinyML task started");
    setupTinyML();
    Serial.println("TinyML setup completed");

    while (1)
    {

        SensorData_t sensorData;
        if (xQueueToTinyML != NULL && xQueueReceive(xQueueToTinyML, &sensorData, 0) == pdTRUE) {
            // Prepare input data (e.g., sensor readings)
            // For a simple example, let's assume a single float input
            input->data.f[0] = sensorData.temperature;
            input->data.f[1] = sensorData.humidity;
        } else {
            // Use default values if no data
            input->data.f[0] = 25.0;
            input->data.f[1] = 50.0;
        }

        // Run inference
        TfLiteStatus invoke_status = interpreter->Invoke();
        if (invoke_status != kTfLiteOk)
        {
            error_reporter->Report("Invoke failed");
            return;
        }

        // Get and process output
        float result = output->data.f[0];
        Serial.print("Inference result: ");
        Serial.println(result);

        // Assume anomaly if result > 0.5
        if (result > 0.5) {
            Serial.println("Anomaly detected!");
        } else {
            Serial.println("Normal condition.");
        }

        Serial.println("TinyML inference done, waiting 5s");
        vTaskDelay(5000);
    }
}