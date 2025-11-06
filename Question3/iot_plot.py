import time
import matplotlib.pyplot as plt
import iotmonitor

data = iotmonitor.get_readings(30, 2)

temps, hums, batts = [], [], []

plt.figure(figsize=(6, 8))
plt.suptitle("IoT Sensor Monitoring", fontsize=14)

for (t, h, b) in data:
    temps.append(t)
    hums.append(h)
    batts.append(b)

    plt.clf()
    plt.subplot(3, 1, 1)
    plt.plot(temps, marker='o')
    plt.ylabel("Temp (°C)")

    plt.subplot(3, 1, 2)
    plt.plot(hums, marker='o')
    plt.ylabel("Humidity (%)")

    plt.subplot(3, 1, 3)
    plt.plot(batts, marker='o')
    plt.ylabel("Battery (%)")

    plt.pause(2)

plt.savefig("iot_results.png")
print("Graph saved as iot_results.png")
