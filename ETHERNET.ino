#include <UIPEthernet.h> // Librería para ENC28J60
#include <SPI.h>

// MAC del módulo ENC28J60 (única en tu red)
byte mac[] = { 0xDE, 0xAD, 0xBE, 0xEF, 0x01, 0x02 };

// IP estática del ESP32 (misma subred que tu PC)
IPAddress ip(192,168,56,2); 

// Puerto del servidor web
EthernetServer server(80);

// Pin del LED
int ledPin = 2;
bool ledState = false;


void setup() {
  Serial.begin(115200);
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);

  Serial.println("Inicializando Ethernet...");
  if (Ethernet.begin(mac) == 0) {
    Serial.println("Error: No se pudo inicializar Ethernet");
    Serial.println("Usando IP estática...");
    Ethernet.begin(mac, ip); // Intenta con IP fija
  }
  delay(1000);
  Serial.print("IP asignada: ");
  Serial.println(Ethernet.localIP());

  server.begin();
}


void loop() {
  // Espera clientes
  EthernetClient client = server.available();
  if (client) {
    String request = client.readStringUntil('\r');
    Serial.println(request); // Muestra la petición HTTP
    client.flush();

    // Detecta comandos para encender o apagar LED
    if (request.indexOf("/LED=ON") != -1) {
      ledState = true;
    }
    if (request.indexOf("/LED=OFF") != -1) {
      ledState = false;
    }

    // Actualiza estado del LED
    digitalWrite(ledPin, ledState);

    // Responde con página web
    client.println("HTTP/1.1 200 OK");
    client.println("Content-Type: text/html");
    client.println();
    client.println("<html><body>");
    client.println("<h1>Control de LED</h1>");
    client.println("<p>LED es " + String(ledState ? "ENCENDIDO" : "APAGADO") + "</p>");
    client.println("<a href=\"/LED=ON\"><button>Encender</button></a>");
    client.println("<a href=\"/LED=OFF\"><button>Apagar</button></a>");
    client.println("</body></html>");
    client.stop(); // Cierra la conexión
  }
}
