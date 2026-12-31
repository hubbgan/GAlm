# GAlm
GAlm is guitar multi-effect with daisy seed, 3 footswitches, 2x input jack, 2x output jack, aux in, aux out, expression pedal port and extension port.
![img_0.png](hardware/Images/img_0.png)

# How to
## Program daisy seed
To program seed you need 
- compile program
  - go to the ./firmware/code/seed in the terminal
  - write command "make"
- put daisy seed in a dfu mode
  - connect seed with your computer
  - hold "BOOT" button
  - press and release "RESET" button
  - don't forget to release "BOOT" button
- program seed
  - just write command "make program-dfu" in same directory
## Program stm - LINUX
- install STM32CubeIDE for Visual Studio Code in vs code
- in vs code open [stm_code](firmware/code/stm/stm_code)
- hit build in the left bottom corner
- install st link tools by sudo apt install stlink-tools
- connect st link to the board on test points !remember always unplug power when you programming
- write in the terminal st-info --probe and check for errors
- then write st-flash write path_to_.bin_file 0x08000000

# Ports
| Quantity |     Name     | Type |
|:--------:|:------------:|:----:|
|    2     |     Jack     |  IN  |
|    2     |     Jack     | OUT  |
|    1     |     Aux      |  IN  |
|    1     |     Aux      | OUT  |
|    1     | DC Jack (9V) |  IN  |
|    1     |   EXP Ped    |  IN  |
|    1     |  Extension   | OUT  |
  
# Parts
### Label of all parts you can find in a [Main.csv](Main.csv)!

# Schematics & PCB
Schematics you can find in a [Main.kicad_sch](hardware/pcb/Main/Main.kicad_sch) and PCB layout in a [Main.kicad_pcb](hardware/pcb/Main/Main.kicad_pcb).  
Whole project [Main.kicad_pro](hardware/pcb/Main/Main.kicad_pro)

Photos:
 - ![img_1.png](hardware/Images/img_1.png)
 - ![img_2.png](hardware/Images/img_2.png)
 - ![img_3.png](hardware/Images/img_3.png)
 - ![img_4.png](hardware/Images/img_4.png)

# Future plans
- Make desktop application
- Make language to make effects
- Make drivers
- Make case