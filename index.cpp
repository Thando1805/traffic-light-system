#include <iostream>
#include <chrono>
#include <vector>
#include <thread>
#include <string>

using namespace std; 

class TrafficSignal {
protected:
	string name;
	bool isActive;

public:
	TrafficSignal(const string& n): name(n), isActive(false){}

	virtual void activate() = 0; 
	virtual void deactivate() = 0; 
	virtual void display() = 0; 

	virtual ~ TrafficSignal(){}
};

class VehicleLight : public TrafficSignal {
public:
	enum State {RED, YELLOW, GREEN};
	State currentState; 

public:
	VehicleLight(const string& n): TrafficSignal(n), currentState(RED){}

	void activate() override {
		isActive = true;
		currentState = GREEN; 
	}

	void deactivate() override {
		isActive = false;
		currentState = RED; 
	}

	void setState(State newState) {
		currentState = newState; 
	}

	State getState() const {
		return currentState; 
	}

	void display() override {
		cout << name << "Vehicle Light: "; 
		switch (currentState) {
		case RED: cout << "🔴RED"; break;
		case YELLOW: cout << "🟡YELLOW"; break; 
		case GREEN: cout << "🟢GREEN"; break; 
		}
		cout << endl; 
	}
};

class PedestrianLight : public TrafficSignal {
private:
	bool walkSignal; 

public:
	PedestrianLight(const string& n): TrafficSignal(n), walkSignal(false){}

	void activate() override {
		isActive = true;
		walkSignal = true; 
	}

	void deactivate() override {
		isActive = false;
		walkSignal = false; 
	}

	void setWalk(bool walk) {
		walkSignal = walk; 
	}

	void display() override {
		cout << name << "Pedestrian Light: "; 
		if (walkSignal) {
			cout << "🚶 WALK"; 
		}
		else {
			cout << "✋ DON'T WALK"; 
		}
		cout << endl; 
	}
};

class Intersection {
private:
	vector<TrafficSignal*>signals; 
	VehicleLight* northSouthLight; 
	VehicleLight* eastWestLight; 
	PedestrianLight* northPedestrian; 
	PedestrianLight* southPedestrian; 
	PedestrianLight* eastPedestrian; 
	PedestrianLight* westPedestrian; 

public:
	Intersection() {
		northSouthLight = new VehicleLight("North-South");
		eastWestLight = new VehicleLight("East-West"); 

		northPedestrian = new PedestrianLight("North"); 
		southPedestrian = new PedestrianLight("South"); 
		eastPedestrian = new PedestrianLight("East"); 
		westPedestrian = new PedestrianLight("West"); 

		signals.push_back(northSouthLight); 
		signals.push_back(eastWestLight); 
		signals.push_back(northPedestrian);
		signals.push_back(southPedestrian);
		signals.push_back(eastPedestrian);
		signals.push_back(westPedestrian); 

		//Initialize state
		northSouthLight->setState(VehicleLight::RED); 
		eastWestLight->setState(VehicleLight::GREEN); 
		northPedestrian->setWalk(false);
		southPedestrian->setWalk(false);
		eastPedestrian->setWalk(true);
		westPedestrian->setWalk(true); 


	}

	~Intersection() {
		for (auto signal : signals) {
			delete signal; 
		}
	}

	void cycle() {
		cout << "\n===CYCLE START===\n"; 

		//Phase 1: East-West Green, North-South Red 
		cout << "\nPhase 1: East-West Go, North-South STOP\n"; 
		eastWestLight->setState(VehicleLight::GREEN); 
		northSouthLight->setState(VehicleLight::RED); 
		eastPedestrian->setWalk(true);
		westPedestrian->setWalk(true); 
		northPedestrian->setWalk(false);
		southPedestrian->setWalk(false); 
		displayAll();
		wait(5); 

		//Phase 2: East-West Yellow
		cout << "\nPhase 2: East-West YELLOW\n";
		eastWestLight->setState(VehicleLight::YELLOW);
		eastPedestrian->setWalk(false); 
		eastPedestrian->setWalk(false); 
		displayAll();
		wait(2);

		//Phase 3: All Red (safety interval)
		cout << "\nPhase 3: ALL RED (Safety Interval)\n";
		eastWestLight->setState(VehicleLight::RED);
		northSouthLight->setState(VehicleLight::RED); 
		displayAll(); 
		wait(1); 

		//Phase 4: North-South Green, Esat-West Red
		cout << "\nPhase 4: North-South GO, East-West STOP\n";
		northSouthLight->setState(VehicleLight::GREEN);
		eastWestLight->setState(VehicleLight::RED); 
		northPedestrian->setWalk(true); 
		southPedestrian->setWalk(true); 
		displayAll();
		wait(5); 

		//Phase 5: North-South Yellow
		cout << "\nPhase 5: North-South YELLOW\n"; 
		northSouthLight->setState(VehicleLight::YELLOW);
		northPedestrian->setWalk(false); 
		southPedestrian->setWalk(false); 
		displayAll(); 
		wait(2); 

		//Phase 6: All Red again
		cout << "\nPhase 6: ALL RED (Safety Interval)\n";
		northSouthLight->setState(VehicleLight::RED);
		eastWestLight->setState(VehicleLight::RED); 
		displayAll();
		wait(1); 

	}

	void displayAll() {
		for (auto signal : signals) {
			signal->display(); 
		}
	}

	void wait(int seconds) {
		cout << "Waiting" << seconds << " seconds..\n"; 
		this_thread::sleep_for(chrono::seconds(seconds)); 
	}

	void emergencyMode() {
		cout << "\n🚨EMERGENCY MODE ACTIVATED🚨\n";
		northSouthLight->setState(VehicleLight::RED);
		eastWestLight->setState(VehicleLight::RED); 
		northPedestrian->setWalk(false);
		southPedestrian->setWalk(false);
		eastPedestrian->setWalk(false);
		westPedestrian->setWalk(false); 
		displayAll(); 
		cout << "All lights RED until emergency passes.\n"; 
	}
};

int main() {
	Intersection intersection; 
	int choice;

	cout << "ADVANCED TRAFFIC INTERSECTION SIMULATION\n"; 
	cout << "==============================================="; 

	do {
		cout << "\nMenu:\n";
		cout << "1. Run one cycle\n";
		cout << "2. Run multiple cycles\n";
		cout << "3. Emergency mode\n";
		cout << "4. Display current state\n";
		cout << "5. Exit\n";
		cout << "Choice: ";
		cin >> choice;

		switch (choice) {
		case 1:
			intersection.cycle();
			break;
		case 2:
			int cycles; 
			cout << "How many cycles: ";
			cin >> cycles;
			for (int i = 0; i < cycles; i++) {
				cout << "\n===Cycle" << (i + 1) << " ==="; 
				intersection.cycle(); 
			}
			break;
		case 3:
			intersection.emergencyMode(); 
			break;
		case 4:
			cout << "\nCurrent Intersection State: \n";
			intersection.displayAll(); 
			break; 
		case 5:
			cout << "Exiting simulation.\n";
			break; 
		default:
			cout << "Invalid choice.\n"; 
		}
	} while (choice != 5); 
	return 0; 
}