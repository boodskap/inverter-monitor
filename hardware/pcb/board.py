"""Inverter battery monitor board. x and y are the case's own (as in case.part.txt)."""
from boardkit import Board, run
b = Board("inverter_monitor", "Inverter battery monitor board",
          # The corner is left out for the battery pack's wires. The wall screws lie beyond x = -30 and 30
          outline=[(-29.6, 44.4), (-25.2, 44.4), (-25.2, 41.7, .5), (29.6, 41.7), (29.6, 74.7), (-29.6, 74.7)],
          radius=0.6, holes=[(26.5, 43.9, 2.2), (-21.0, 43.9, 2.2), (26.5, 72.2, 2.2), (-27.0, 72.2, 2.2)],
          texts=[("G", -8.35, 66.95, {"size": 0.8}), ("LIPO", -25.4, 55.2, {"size": 0.9})],
          notes=["Pins as in inverter_monitor.ino: D0 battery voltage, D6 buzzer (LOW = on), D7 probe.",
                 "LEADS comes from the fused leads: a 1 A fuse and 220k are in EACH lead, at the battery's terminals.",
                 "Never connect LEADS without them."])
b.core(xiao=(1.4, 57.0), wio=(20.0, 57.0), rot=0, d0="SENSE", d6="BUZZER", d7="PROBE")
b.battery(plug=(-26.4, 50.4), fet=(16.5, 64.2), res=(21.3, 64.2))
b.radio_caps(c10u=(16.5, 60.4), c100n=(21.3, 60.4))
B = "Voltage of the inverter battery (fuse and 220k in each lead)"
b.jst("J2", "XH", 2, "LEADS", {1: "LEAD_P", 2: "GND"}, (-21.4, 71.5), 0, {1: "+", 2: "-"}, B)
b.res("R2", "33k", {1: "LEAD_P", 2: "GND"}, (-26.6, 61.0), 90, block=B)
b.add("D2", "Diode:1N4148W", "Diode_SMD:D_SOD-123", "1N4148W", {1: "LEAD_P", 2: "GND"}, (-22.8, 61.0), 90, "1N4148W", "Diode, SOD-123, against swapped battery leads", B)
b.res("R3", "10k", {1: "LEAD_P", 2: "SENSE"}, (-19.2, 61.6), 90, block=B)
b.cap("C3", "100nF", {1: "SENSE", 2: "GND"}, (-15.6, 61.6), 90, "0805", "X7R 50 V", B)
B = "Temperature probe (DS18B20)"
b.jst("J3", "XH", 3, "PROBE", {1: "+3V3", 2: "PROBE", 3: "GND"}, (-13.0, 71.5), 0, {1: "3V", 2: "D", 3: "G"}, B)
b.res("R6", "4.7k", {1: "+3V3", 2: "PROBE"}, (9.5, 71.2), 90, block=B)
B = "Buzzer"
b.pnp_switch(2, "BUZZER", "BUZZ+", q=(-10.6, 60.6), rb=(-0.9, 51.0), rp=(3.7, 51.0), block=B)
b.add("BZ1", "Device:Buzzer", "Buzzer_Beeper:Buzzer_12x9.5RM7.6", "3V active", {1: "BUZZ+", 2: "GND"}, (-18.0, 51.5), 0, "Active 3 V, 12 x 9.5 mm, pins 7.6 mm", "Active buzzer 3 V, 12 mm, at most 30 mA", B, {1: "+"})
b.add("D1", "Diode:1N4148W", "Diode_SMD:D_SOD-123", "1N4148W", {1: "BUZZ+", 2: "GND"}, (-13.4, 43.8), 0, "1N4148W", "Diode, SOD-123, takes the buzzer coil's kick", B)
run(b)
