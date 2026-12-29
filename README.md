# Whiteboard-Drawing-System
Co-developed Joystick controlled drawing system for a whiteboard. The system uses a Nucleo microcontroller-based to read the input of a joystick and control two stepper motors. The stepper motors are connected to a cable driven pulley mechanism attached to a white board marker.

Co-developed with Jeniffer Ravenburg in 2021 for academic course final project. 

## 1.0 Theory of Operation
The powered microcontroller uses two Analog to Digital Converters (ADC) to interpret the input from the toggle. Depending on the position of the toggle, the two stepper motors will rotate in different directions to wind or unwind a spool of thread. The thread operates a pulley system that is suction cupped to a whiteboard with a marker tied between the two strings. This system allows the user to draw on a white board with a toggle.

## 2.0 Design Details
### 2.1 Analog Toggle
The input to the system is an analog toggle. The five pins to the toggle are labeled VCC, GND, SX, SY, and SW. VCC stands for the 5-volt input power, and GND stands for Ground wire. The toggle is similar to two potentiometers on a graph with a X and Y axis. Depending on the position of the toggle, the SX and SY wires return to the microcontroller a value between 0 and 1024. These two pins are initialized as analog pins in the program. The X and Y returned values for the center of the toggle are around 512, 512. The reason the value is about 512 in both directions, is because of the manufacturer error when creating this module. The marginal error is accounted for in the program. Lastly, the toggle includes a pin that is labeled SW, which is the switch or “press to select” push button. This pin is an optional feature of the toggle which was not used in the design because of the time constraint. The design schematic is shown in Figure 1.

 <img width="975" height="742" alt="image" src="https://github.com/user-attachments/assets/e9f82818-771f-4a3b-95ce-c715834bc399" />
Figure 1: Schematic of the design

### 2.2 Stepper Motors
Both stepper motors are the same physical design but are placed on opposite sides of the whiteboard as shown in Figure 2. Both of the stepper motors are attached to a ULN2003 stepper motor driver module. The stepper motors model is a 28BYJ-48 which has 4 phases and uses a 5-volt power source. The stepper motors are placed in a wood block with the approximate dimensions 3.5 x 1.5 x 3.25 inches. Two screws were screwed into the two holes on either side of the stepper motor and into the wood block to secure the motor and weigh it down.

<img width="705" height="538" alt="image" src="https://github.com/user-attachments/assets/6d9409ab-6932-4d2e-a725-66a2b9e64a92" />
Figure 2: Final Project Drawn Design

### 2.3 Spool of String
Two paper clips were cut using wire cutters and using hot glue were attached to the flat sides of the stepper motor. The paper clips were cut in such a way that there was a curved side such that the string would not fall off the edge. A regular wire was wrapped around the base to give more support to the paper clip wire. Another wire was then attached to the end to give more resistance to keeping the string on the paper clip wires. The wires are approximately 1.25 inches in length.
A keyring was attached centered at the top of the wood block to lead the string in the correct direction and take some pressure off the stepper motor. The keyring that is used is approximately 1 inch diameter. The design does not specify the length of the string because the length is relative to how large the user wants their image to be on a whiteboard. Figure 2 shows an image of the wood block with a glued keyring on top. 

<img width="469" height="428" alt="image" src="https://github.com/user-attachments/assets/43665624-d4bb-4116-a32b-012a649e94f7" />
Figure 3: Stepper Motor in a wooden block

### 2.4 Pulley System
The design is flexible for the user to decide how big the image will be on a whiteboard depending on the length of the string and distance between the two suction cups placed on the whiteboard. The suction cups are 1.75  inches in diameter and can hold up to 5 pounds in weight. The suction cups have a small hook in the center of the cups which allow for the string to slide through. The two strings are looped through the suction cups and then both tied to a binder clip which is approximately 2 x 1 x 1.25 inches. The binder clip easily closes around a whiteboard marker of 0.30 inches in diameter. Our design uses a whiteboard marker that is 3.5 inches in length. As the strings wrap around the spool of thread, it changes the position of the marker on the whiteboard. 

<img width="506" height="674" alt="image" src="https://github.com/user-attachments/assets/49d6724a-64a0-45ec-92df-d7d1c708e794" />
Figure 4: Pulley System
