# Smart-Bank-Locker-Security-System
An embedded secuirty built using Arduino Uno, designed to detect unauthorised access through load cell weight monitoring, sensor fusion, and audible alarms.
The project integrates keypad authentication, LCD Display, and multiple sensors to create a smart, secure theft detection system.

Features 
- 4x4 Keypad used for entering weight to be removed from the locker.
- Weight based theft detection, it used HX711 load cell to detect changes in stored gold or jewellery weight.
- Multisensor intrusion detection : IR sensor for motion, Sound sensor for noise detection and vibration sesnor for tampering.
- LCD interface to show weight, theft alarm message and instructions.
- Siren Buzzer is triggered when weight mismatch which is theft is detected.

WorkFlow 
- user enters weight, actual weight is displayed.
- load cell measures real time actual weight.
- if the entered weight is more than the actual weight then theft alarm is triggered.
- or if the entered weight is less than actual weight but the weight removed is more than entered the alarm is triggered.
- LCD displays system status.

3D printing 
- for the HX711 load sensor, the weight measuring plate was 3d printed, the 3d printed model was designed on tinkercad. 
