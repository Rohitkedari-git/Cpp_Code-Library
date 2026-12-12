#include <iostream>
#include <vector>
#include <thread>
#include <chrono>

struct Coordinates {
    double latitude;
    double longitude;
};

// Base interface for location services
class ILocationProvider {
public:
    virtual Coordinates getCurrentLocation() = 0;
    virtual ~ILocationProvider() = default;
};

// Mock implementation for testing
class MockLocationProvider : public ILocationProvider {
private:
    std::vector<Coordinates> route;
    size_t currentIndex = 0;

public:
    MockLocationProvider(const std::vector<Coordinates>& mockRoute) 
        : route(mockRoute) {}

    Coordinates getCurrentLocation() override {
        if (route.empty()) return {0.0, 0.0};
        
        Coordinates current = route[currentIndex];
        // Advance to the next coordinate on each call
        currentIndex = (currentIndex + 1) % route.size(); 
        return current;
    }
};

int main() {
    // Define a fake route
    std::vector<Coordinates> fakeRoute = {
        {19.0760, 72.8777}, // Mumbai
        {18.5204, 73.8567}, // Pune
        {19.0948, 74.7480}  // Ahilyanagar
    };

    MockLocationProvider mockGPS(fakeRoute);

    // Simulate reading GPS updates
    for (int i = 0; i < 4; ++i) {
        Coordinates loc = mockGPS.getCurrentLocation();
        std::cout << "Mock Location -> Lat: " << loc.latitude 
                  << ", Lon: " << loc.longitude << "\n";
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    return 0;
}
