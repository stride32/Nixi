

1. Central Application class
 - starts everything and has a run() and a cleanup() method
 - has a main loop

2. Services
 - One virtual class called Service that other classes inherit from. For example: AgentService, TextToSpeechService, ConversationService

3. One orchestrator class
 - it detects input events and manages every service

4. Turn system + state machine
 - important for interrupting
 - has a state like "processing message" or "listening"

5. Just don't restart the project again