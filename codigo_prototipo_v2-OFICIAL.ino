#define triggerSensor 28
#define readSensor 33
#define botao 21
#define motorDianteiro 22
#define motorTraseiro 26
#define ledNulo 45
#define ledAmarelo 42
#define ledVerde 43
#define ledVermelho 44

byte estadoAnteriorBotao = LOW;
byte Funcionamento = LOW;
unsigned long debounceDuration = 50; //milissegundos para manter pressionado
unsigned long lastTimeButtonChanged = 0;

long sensorDeltaT;
int distancia;

byte estaSelecionado = 0;
int ledSelecionado;
 
void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  pinMode(triggerSensor, OUTPUT);
  pinMode(readSensor, INPUT);
  pinMode(botao, INPUT);
  pinMode(ledNulo, OUTPUT);
  pinMode(ledAmarelo, OUTPUT);
  pinMode(ledVerde, OUTPUT);
  pinMode(ledVermelho, OUTPUT);
  pinMode(motorDianteiro, OUTPUT);  pinMode(motorTraseiro, OUTPUT);
  digitalWrite(motorDianteiro, LOW);  digitalWrite(motorTraseiro, LOW);
}

void loop() {
  checarBotao();
  sinalSensor();
  if (Funcionamento) {
    selecao();
  }
}

void sinalSensor() {
  digitalWrite(triggerSensor, LOW);
  delayMicroseconds(2);
  digitalWrite(triggerSensor, HIGH);
  delayMicroseconds(10);
  digitalWrite(triggerSensor, LOW);
  sensorDeltaT = pulseIn(readSensor, HIGH);
  distancia = sensorDeltaT * 0.034 / 2;
  Serial.print("Distancia: ");
  Serial.println(distancia);
}

void checarBotao () {
    if (millis() - lastTimeButtonChanged > debounceDuration) { //evitar bouncing
    byte estadoBotao = digitalRead(botao);
    if (estadoBotao != estadoAnteriorBotao) {
      lastTimeButtonChanged = millis();
      estadoAnteriorBotao = estadoBotao;
      if (estadoBotao == LOW) {
        Funcionamento = (Funcionamento == HIGH) ? LOW:HIGH;
        Serial.print("Botao apertado");
        Serial.print("\t|\tFuncionamento: ");
        Serial.println(Funcionamento);
        acionamentoSistema();
      }
    }
  }
}

void acionamentoSistema () {
  digitalWrite(motorDianteiro, Funcionamento);  digitalWrite(motorTraseiro, Funcionamento);
  digitalWrite(ledVermelho, LOW);
  digitalWrite(ledVerde, LOW);
  digitalWrite(ledNulo, LOW);
  digitalWrite(ledAmarelo, LOW);
}

void selecao() {
  estaSelecionado = (digitalRead(ledVermelho) == digitalRead(ledVerde) == digitalRead(ledNulo) == digitalRead(ledAmarelo)) ? 0:1;
  Serial.print(estaSelecionado);
  Serial.println(" Led está ligado");
  if (estaSelecionado == 0 && distancia <= 13.0) {
    ledSelecionado = random(ledAmarelo, (ledNulo+1));
    digitalWrite(ledSelecionado, HIGH);
    Serial.print("O Led da porta ");
    Serial.print(ledSelecionado);
    Serial.println(" esta selecionado");
  }
  else if (estaSelecionado == 1 && distancia > 13.0) {
    digitalWrite(ledSelecionado, LOW);
    Serial.println("O Led selecionado foi desligado");
  }
}
