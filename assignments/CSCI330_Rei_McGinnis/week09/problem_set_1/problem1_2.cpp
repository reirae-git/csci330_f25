#include <iostream>
#include <string>
#include <vector>

// Event handler function type
typedef void (*EventHandler)(const std::string& event_data);

// TODO: Implement different event handlers
void log_handler(const std::string& event_data) {
  std::cout << "[LOG 2024-10-31] " << event_data << std::endl;
}

void alert_handler(const std::string& event_data) {
  std::cout << "ALERT: " << event_data << std::endl;
}

void debug_handler(const std::string& event_data) {
  std::cout << "Debug: " << event_data << std::endl;
}

class EventSystem {
 private:
  std::vector<EventHandler> handlers;

 public:
  // TODO: Add method to register handlers
  void register_handler(EventHandler handler) { handlers.push_back(handler); }

  // TODO: Add method to fire events to all handlers
  void fire_event(const std::string& event_data) {
    for (EventHandler handler : handlers) {
      handler(event_data);
    }
  }

  // TODO: Add method to show registered handler count
  size_t get_handler_count() const { return handlers.size(); }
};
int main() {
  EventSystem event_system;
  event_system.register_handler(EventHandler(log_handler));
  event_system.register_handler(EventHandler(alert_handler));
  event_system.register_handler(EventHandler(debug_handler));
  event_system.fire_event("Test 1");
  event_system.fire_event("Test 2");
  event_system.fire_event("Test 3");
  // TODO: Register handlers
  // TODO: Fire some test events
  // TODO: Show system working with multiple handlers

  return 0;
}