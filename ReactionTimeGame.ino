const int greenPin { 12 };
const int yellowPin { 10 };
const int redPin { 8 };
const int buttonPin { 2 };

unsigned long startTime { 0 };
unsigned long waitTime { 0 };
unsigned long bestTime { 99999 };
int state { 0 };
int lastButton { HIGH };

void setup() {
  pinMode(greenPin, OUTPUT);
  pinMode(yellowPin, OUTPUT);
  pinMode(redPin, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP);
  Serial.begin(9600);
  randomSeed(analogRead(A0));
}

void loop() {
  int button = digitalRead(buttonPin);
  bool pressed = (button == LOW && lastButton == HIGH);
  lastButton = button;

  if (state == 0) {                        
    if (pressed) {
      waitTime = random(2000, 5000);
      startTime = millis();
      digitalWrite(yellowPin, HIGH);
      state = 1;
      delay(50);
    }
  }
  else if (state == 1) {                   
    if (pressed) {                         
      digitalWrite(yellowPin, LOW);
      Serial.println("Too early!");
      for (int i = 0; i < 3; i++) {
        digitalWrite(redPin, HIGH);
        delay(200);
        digitalWrite(redPin, LOW);
        delay(200);
      }
      state = 0;
    }
    else if (millis() - startTime >= waitTime) {  
      digitalWrite(yellowPin, LOW);
      digitalWrite(greenPin, HIGH);
      startTime = millis();
      state = 2;
    }
  }
  else if (state == 2) {                  
    if (pressed) {

      unsigned long reaction = millis() - startTime;
      
      digitalWrite(greenPin, LOW);
      Serial.print("Reaction: ");
      Serial.print(reaction);
      Serial.println(" ms");

      if (reaction < bestTime) {      
        bestTime = reaction;           
        Serial.println("You beat your high score!");
      }

      Serial.print("Best: ");
      Serial.print(bestTime);
      Serial.println(" ms");

      state = 0;
      delay(50);
    }
  }
}