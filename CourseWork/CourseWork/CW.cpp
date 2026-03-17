#include <iostream>
using namespace std;

class Vehicle {
protected:
	string brand;
	int year;
public:
	Vehicle() {
		brand = "Unknown";
		year = -1;
	}
	Vehicle(string brnd, int yer = 0) {
		brand = brnd;
		year = yer;
	}
	void start() const{
		cout << brand << " is starting up..." << endl;
	}
	void stop() const{
		cout << brand << " is shutting down." << endl;
	}
	virtual void printInfo() = 0;

};
class LandVehicle:public Vehicle {
protected:
	int wheelCount;
	string terrainType;
public:
	LandVehicle() {
		wheelCount = -1;
		terrainType = "Unknown";
	}
	LandVehicle(int wheelC, string b , int y, string terrain = "Asphalt"):Vehicle(b,y) {
		wheelCount = wheelC;
		terrainType = terrain;
	}
	void checkTyrePressure() const{
		cout << "Checking " << wheelCount << " tyres... All pressures are nominal." << endl;
	}
	void engageHandbrake() const{
		cout << "Handbrake engaged. The vehicle is now secured on " << terrainType << " terrain." << endl;
	}
	void printInfo() {
		cout << "Brand: " << brand << " Year: " << year << endl;
		cout << "Wheels: " << wheelCount << "  Terrain: " << terrainType << endl;
		cout << endl;
		cout << endl;
	}
};
class AirVehicle :public Vehicle {
protected:
	int maxAltitude;
	bool hasAutopilot;
public:
	AirVehicle() {
		maxAltitude = -1;
		hasAutopilot = false;
	}
	AirVehicle(int maxAlt, string b, int y , bool Autopilot = false):Vehicle(b, y) {
		maxAltitude = maxAlt;
		hasAutopilot = Autopilot;
	}
	void checkAltimeter() const{
		cout << "Checking sensors... Altitude set to " << maxAltitude << "ft." << endl;
	}
	void signalATC() const{
		cout << brand << " requesting clearance from tower." << endl;
	}
	void printInfo() override {
		cout << "AirVehicle: " << brand << "  Year : "<< year << " "<< "  Max Alt : " << maxAltitude << "ft" << endl;
		cout << endl;
		cout << endl;
	}
};
class Car :public LandVehicle {
protected:
	string fuelType;
	int doorCount;
public:
	Car() {
		fuelType = "Unknown";
		doorCount = -1;
	}
	Car(string fuel, int doorC, int wheelC, string terrain, string brand, int year) : LandVehicle(wheelC, brand, year, terrain) {
		fuelType = fuel;
		doorCount = doorC;
	}
	void activateWipers() {
		cout << "Wipers activated. Clearing the windshield of debris." << endl;
	}
	void lockDoors() {
		cout << "All " << doorCount << " doors have been electronically locked." << endl;
	}
	void printInfo() override {
		cout << "Brand: " << brand << " Year: " << year << endl;
		cout << "Fuel: " << fuelType << "  Doors: " << doorCount << endl;
		cout << endl;
		cout << endl;
	}
};
class Plane :public AirVehicle {
protected:
	int engineCount;
	string AirlineName;
public:
	Plane() {
		engineCount = -1;
		AirlineName = "Unknown";
	}
	Plane(int engC, int maxAlt, string b, int y, bool Autopilot, string AirlName = "Unknown") :AirVehicle(maxAlt, b, y, Autopilot) {
		engineCount = engC;
		AirlineName = AirlName;
	}
	void toggleAutoPilot() {
		if (hasAutopilot == false) {
			cout << "There is no autopilot on this plane!" << endl;
		}
		else {
			cout << "Autopilot system initialized for " << AirlineName << " flight." << endl;
		}
	}
	void announceLanding() {
		cout << "PA System: 'Ladies and gentlemen, we are beginning our final descent.'" << endl;
	}
	void printInfo() override {
		cout << "Plane: " << brand << " with " << engineCount << " engines. Flight Ceiling: " << maxAltitude << endl;
		cout << endl;
		cout << endl;
	}
};
class ElectricCar :public Car {
protected:
	int batteryCapacity;
	int range;
public:
	ElectricCar() {
		batteryCapacity = -1;
		range = -1;
	}
	ElectricCar(int battCap, string fuel, int doorC, int wheelC, string terrain, string brand, int year, int rang = -1) :Car(fuel,doorC,wheelC,terrain,brand,year) {
		batteryCapacity = battCap;
		range = rang;
	}
	void chargeBattery() {
		batteryCapacity = 100;
		cout << "Charging... " << brand << " is now at 100% energy." << endl;
	}
	void calculateRemainingRange() {
		int currentCharge = range * 5;
		cout << "Estimated range based on " << range << "% charge is " << currentCharge << " km." << endl;
	}
	void printInfo() override {
		cout << "Brand: " << brand << endl;
		cout << "Battery: " << batteryCapacity << " kWh "<<" Range :  " << range << endl;
		cout << endl;
		cout << endl;
	}

};
class SportElectricCar :public ElectricCar {
protected:
	double zeroToSixty;
	int spoilerAngle;
public:
	SportElectricCar() {
		zeroToSixty = -1.0;
		spoilerAngle = -1;
	}
	SportElectricCar(double zeroSix, int battCap, string fuel, int doorC, int wheelC, string terrain, string brand, int year, int rang, int spoilerAng=-1) :ElectricCar(battCap, fuel, doorC, wheelC, terrain, brand, year, rang) {
		zeroToSixty = zeroSix;
		spoilerAngle = spoilerAng;
	}
	void launchControl() {
		cout << "Launch Control Active! Maximum torque applied. 0-60 in " << zeroToSixty << "s." << endl;
	}
	void regenerativeBraking() {
		cout << "Braking... Kinetic energy recovered to the " << batteryCapacity << "kWh battery." << endl;
	}
	void printInfo() override {
		cout << "Brand: " << brand << " High Performance Edition" << endl;
		cout << "   0-60mph: " << zeroToSixty << "  Spoiler Angle: " << spoilerAngle << " degrees" << endl;
		cout << endl;
		cout << endl;
	}
};

void main() {
	LandVehicle* landVehicles[2]{new LandVehicle(), new LandVehicle(4,"Opel",2000)};
	AirVehicle* airVehicles[3]{new AirVehicle(), new AirVehicle(1000,"Boeing",2005,true), new AirVehicle(2000,"Jetson", 2020,false)};
	Car* cars[2]{ new Car(),new Car("Bensin",4,4,"Ground","Mercedes",2000)};
	Plane* planes[2]{ new Plane(),new Plane(4,6000,"Airbus",2009,true,"Qatar Airways")};
	ElectricCar* electricCars[2]{ new ElectricCar(),new ElectricCar(100,"El",4,4,"Asphalt","Tesla",2024,100000)};
	SportElectricCar* sportElectricCars[2]{ new SportElectricCar(),new SportElectricCar(1.5,150,"El",2,4,"Ground","Tesla",2026,2000000,3)};

	for (int i = 0; i < 2; i++)
	{
		landVehicles[i]->printInfo();
		cars[i]->printInfo();
		planes[i]->printInfo();
		electricCars[i]->printInfo();
		sportElectricCars[i]->printInfo();
	}
	for (int j = 0; j < 3; j++)
	{
		airVehicles[j]->printInfo();
	}
	
	landVehicles[1]->checkTyrePressure();
	cars[1]->lockDoors();
	planes[1]->announceLanding();
	electricCars[1]->chargeBattery();
	sportElectricCars[1]->launchControl();
	airVehicles[1]->signalATC();

}