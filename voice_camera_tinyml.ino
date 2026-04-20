#include <Arduino.h>
#include <PDM.h>

// ====== AUDIO ======
#define AUDIO_BUFFER_SIZE 512
int16_t audio_buffer[AUDIO_BUFFER_SIZE];
volatile int samples_read = 0;

// ====== SYSTEM STATE ======
bool system_active = true;

// ====== AUDIO CALLBACK ======
void onPDMdata() {
  int bytesAvailable = PDM.available();
  int bytesToRead = min(bytesAvailable, sizeof(audio_buffer));
  PDM.read(audio_buffer, bytesToRead);
  samples_read = bytesToRead / 2;
}

// ====== SETUP ======
void setup() {
  Serial.begin(115200);
  while (!Serial);

  // Microphone init
  PDM.onReceive(onPDMdata);
  PDM.begin(1, 16000);

  Serial.println("Edge AI Voice Camera Ready");
}

// ====== MAIN LOOP ======
void loop() {
  if (!system_active) return;

  if (samples_read > 0) {

    String command = run_inference(audio_buffer);

    if (command == "yes") {
      Serial.println("CAPTURE");
    }

    if (command == "stop") {
      system_active = false;
      Serial.println("STOPPED");
    }

    samples_read = 0;
  }
}

//  REPLACE THIS WITH TFLITE MODEL
String run_inference(int16_t *buffer) {

  /*
    TODO:
    Replace with TensorFlow Lite Micro or Edge Impulse model.
    
    Expected output:
    - "yes"
    - "stop"
    - "noise"
  */

  return "noise";
}