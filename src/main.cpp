#include <Arduino.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

// CẤU HÌNH CHÂN CHO LED 1, LED 2 và BUTTON
#define BUTTON_PIN 0 
#define LED1_PIN 4  
#define LED2_PIN 5  

bool buttonPressed = false;

// --- TASK 1: LED 1 (Nháy 1s) ---
void TaskBlink1(void *pvParameters) {
  pinMode(LED1_PIN, OUTPUT);
  while(1) {
    digitalWrite(LED1_PIN, HIGH);
    vTaskDelay(1000 / portTICK_PERIOD_MS); 
    digitalWrite(LED1_PIN, LOW);
    vTaskDelay(1000 / portTICK_PERIOD_MS);
  }
}

// --- TASK 2: LED 2 (Nháy nhanh 0.2s) ---
void TaskBlink2(void *pvParameters) {
  pinMode(LED2_PIN, OUTPUT);
  while(1) {
    digitalWrite(LED2_PIN, HIGH);
    vTaskDelay(200 / portTICK_PERIOD_MS);
    digitalWrite(LED2_PIN, LOW);
    vTaskDelay(200 / portTICK_PERIOD_MS);
  }
}

// --- TASK 3: Đọc nút BOOT 
void TaskButton(void *pvParameters) {
  // Nút BOOT (GPIO 0) đã có trở kéo lên sẵn, nhấn vào sẽ xuống LOW
  pinMode(BUTTON_PIN, INPUT_PULLUP); 

  while(1) {
    if (digitalRead(BUTTON_PIN) == LOW) {
      if (!buttonPressed) {
        Serial.println("Yolo UNO: Đang nhấn nút BOOT!");
        buttonPressed = true;
      }
    } else {
      buttonPressed = false;
    }
    vTaskDelay(20 / portTICK_PERIOD_MS); // Debounce & nhường CPU
  }
}

void setup() {
  // Khởi động Serial cho Native USB (quan trọng)
  Serial.begin(115200);
  delay(2000); // Chờ 2s để USB nhận diện xong driver trên máy tính
  Serial.println("--- Yolo UNO FreeRTOS Started ---");

  xTaskCreate(TaskBlink1, "Blink 1", 2048, NULL, 1, NULL);
  xTaskCreate(TaskBlink2, "Blink 2", 2048, NULL, 1, NULL);
  xTaskCreate(TaskButton, "Button",  2048, NULL, 2, NULL);
}

void loop() {
  vTaskDelete(NULL);
}