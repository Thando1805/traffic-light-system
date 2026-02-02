import time 
import os 
import sys 

class SimpleTrafficLight:
    def __init__(self):
        self.colors = ['RED','YELLOW', 'GREEN']
        self.current_color = 0
        self.durations = {'RED':5, 'YELLOW':2, 'GREEN':4}

    def clear_screen(self):
        """Clear to console screen"""
        os.system('cls' if os.name == 'nt' else 'clear')

    def display_light(self):
        """Display the current traffic light state"""
        color = self.colors[self.current_color]
    
        # ASCII art representation
        print("\n" + "="*40)
        print("TRAFFIC LIGHT SYSTEM")
        print("="*40)
        print()

        # Draw traffic light
        print(" =========")

        # Red light
        if color == 'RED':
            print("  ||🔴|| RED-STOP")
        else:
            print("  ||⚫||")

        # Yellow Light
        if color == 'YEllOW':
            print("  ||🟡|| YELLOW-CAUTION")
        else:
            print("  ||⚫||")

        # Green light
        if color == 'GREEN':
            print("  ||🟢|| GREEN-GO")
        else:
            print("  ||⚫||")

        print("  ==========")
        print("\n"+"="*40)
        print(f"Current State:{color}")
        print(f"Duration: {self.durations[color]} seconds")
        print("="*40)

    def chage_light(self):
        """Change to the next light"""
        self.current_color = (self.current_color + 1) % len(self.colors)

    def run(self, cycles=3):
        """Run the traffic light for specified cycles"""
        print("Starting Traffic Light Simulation...")
        time.sleep(1)

        for cycle in range(cycles):
            self.display_light()
            duration = self.durations[self.colors[self.current_color]]

            # Countdown timer
            for sec in range(duration,0,-1):
                print(f"Time remaining: {sec} seconds",end='\r')
                time.sleep(1)

            print(""*30,end=('\r'))
            self.chage_light()
        
        print("\n"+"="*40)
        print("Simulation Complete")
        print("="*40)

if __name__ == "__main__":
    light = SimpleTrafficLight()
    cycles = int(input("How many cycles to run? "))
    light.run(cycles)
