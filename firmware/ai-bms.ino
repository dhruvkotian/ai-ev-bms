#include <Arduino.h>
#include <DHT.h>
#include "HX711.h"

// TensorFlow Lite
#include "battery_model.h"
#include "TensorFlowLite_ESP32.h"
#include "tensorflow/lite/micro/all_ops_resolver.h"
#include "tensorflow/lite/micro/micro_interpreter.h"
#include "tensorflow/lite/schema/schema_generated.h"
#include "tensorflow/lite/version.h"

// -------------------- SENSOR SETUP --------------------

// DHT22
#define DHTPIN 4
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);

// HX711 (Load Cell)
#define HX711_DT 16
#define HX711_SCK 17
HX711 scale;

// -------------------- TFLITE SETUP --------------------

const tflite::Model* model;
tflite::MicroInterpreter* interpreter;
TfLiteTensor* input;
TfLiteTensor* output;

constexpr int tensor_arena_size = 10 * 1024;
uint8_t tensor_arena[tensor_arena_size];

// -------------------- SETUP --------------------

void setup() {
    Serial.begin(115200);
    delay(1000);

    Serial.println("AI-Based Battery Monitoring System Starting...");

    // Init sensors
    dht.begin();
    scale.begin(HX711_DT, HX711_SCK);
    scale.set_scale(2280.f);   // Adjust calibration
    scale.tare();

    // Load model
    model = tflite::GetModel(battery_model_tflite);

    if (model->version() != TFLITE_SCHEMA_VERSION) {
        Serial.println("Model schema mismatch!");
        while (1);
    }

    static tflite::AllOpsResolver resolver;

    interpreter = new tflite::MicroInterpreter(
        model, resolver, tensor_arena, tensor_arena_size
    );

    interpreter->AllocateTensors();

    input = interpreter->input(0);
    output = interpreter->output(0);

    Serial.println("System Ready");
}

// -------------------- LOOP --------------------

void loop() {

    // -------- SENSOR READINGS --------
    float temperature = dht.readTemperature();
    float load = scale.get_units(5);

    if (isnan(temperature)) {
        Serial.println("Failed to read DHT!");
        return;
    }

    // -------- PRINT RAW DATA --------
    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.print(" °C | Load: ");
    Serial.println(load);

    // -------- PREPROCESSING --------
    float input_data[2];

    input_data[0] = temperature;
    input_data[1] = load;

    // -------- FEED MODEL --------
    for (int i = 0; i < 2; i++) {
        input->data.f[i] = input_data[i];
    }

    // -------- RUN INFERENCE --------
    TfLiteStatus invoke_status = interpreter->Invoke();

    if (invoke_status != kTfLiteOk) {
        Serial.println("Inference failed!");
        return;
    }

    // -------- OUTPUT --------
    float prediction = output->data.f[0];

    Serial.print("Battery Health Prediction: ");
    Serial.println(prediction);

    // -------- DECISION LOGIC --------
    if (prediction < 0.3) {
        Serial.println("CRITICAL: Battery Failure Risk!");
    } else if (prediction < 0.6) {
        Serial.println("WARNING: Battery Degrading");
    } else {
        Serial.println("Battery Healthy");
    }

    Serial.println("-----------------------------------");

    delay(2000);
}
