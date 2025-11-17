# -*- coding: utf-8 -*-
"""
Created on Wed Nov 20 13:07:24 2024

@author: gabriel
"""

import cv2
import numpy as np
import serial
import time

# Conexión al puerto serie del Arduino
arduino = serial.Serial('COM15', 9600)  # Asegúrate de cambiar 'COM3' por el puerto correcto
time.sleep(2)  # Espera a que la conexión se establezca correctamente

def detect_colors(frame, roi):
    # Extraer la región de interés (ROI)
    x1, y1, x2, y2 = roi
    roi_frame = frame[y1:y2, x1:x2]

    # Convertir la imagen al espacio de color HSV
    hsv_frame = cv2.cvtColor(roi_frame, cv2.COLOR_BGR2HSV)

    # Definir rangos de colores en HSV para verde, rojo y azul
    # Verde
    lower_green = np.array([40, 40, 40])
    upper_green = np.array([80, 255, 255])
    mask_green = cv2.inRange(hsv_frame, lower_green, upper_green)

    # Rojo
    lower_red1 = np.array([0, 120, 70])
    upper_red1 = np.array([10, 255, 255])
    mask_red1 = cv2.inRange(hsv_frame, lower_red1, upper_red1)

    lower_red2 = np.array([170, 120, 70])
    upper_red2 = np.array([180, 255, 255])
    mask_red2 = cv2.inRange(hsv_frame, lower_red2, upper_red2)
    
    mask_red = cv2.add(mask_red1, mask_red2)

    # Azul
    lower_blue = np.array([100, 150, 0])
    upper_blue = np.array([140, 255, 255])
    mask_blue = cv2.inRange(hsv_frame, lower_blue, upper_blue)

    color_detected = None

    # Detectar el color con mayor área
    for color, mask, bgr in [("Green", mask_green, (0, 255, 0)),
                             ("Red", mask_red, (0, 0, 255)),
                             ("Blue", mask_blue, (255, 0, 0))]:
        contours, _ = cv2.findContours(mask, cv2.RETR_TREE, cv2.CHAIN_APPROX_SIMPLE)
        for contour in contours:
            area = cv2.contourArea(contour)
            if area > 500:  # Filtrar áreas pequeñas
                x, y, w, h = cv2.boundingRect(contour)
                # Ajustar coordenadas relativas a la ROI
                cv2.rectangle(frame, (x1 + x, y1 + y), (x1 + x + w, y1 + y + h), bgr, 2)
                cv2.putText(frame, color, (x1 + x, y1 + y - 10), cv2.FONT_HERSHEY_SIMPLEX, 0.6, bgr, 2)
                color_detected = color

    # Dibujar el rectángulo de la ROI en el marco completo
    cv2.rectangle(frame, (x1, y1), (x2, y2), (255, 255, 255), 2)
    
    return frame, color_detected

# Captura de video en tiempo real
cap = cv2.VideoCapture(0)

while True:
    ret, frame = cap.read()
    if not ret:
        break

    # Definir el área central (ROI)
    height, width, _ = frame.shape
    roi_size = 200  # Tamaño del cuadro central
    x_center, y_center = width // 2, height // 2
    x1, y1 = x_center - roi_size // 2, y_center - roi_size // 2
    x2, y2 = x_center + roi_size // 2, y_center + roi_size // 2
    roi = (x1, y1, x2, y2)

    # Detectar colores en el área central
    frame, color_detected = detect_colors(frame, roi)

    # Enviar comandos al Arduino dependiendo del color detectado
    if color_detected == "Red":
        arduino.write(b"red\n")
    elif color_detected == "Green":
        arduino.write(b"green\n")
    elif color_detected == "Blue":
        arduino.write(b"blue\n")
    else:
        arduino.write(b"off\n")  # Si no hay color, apaga todos los LEDs

    # Mostrar la imagen con las detecciones
    cv2.imshow("Color Detection", frame)

    if cv2.waitKey(1) & 0xFF == ord('q'):
        break

cap.release()
cv2.destroyAllWindows()
