# Sistema de Monitoramento de Umidade com Arduino

Projeto desenvolvido em Arduino utilizando sensor DHT11, servo motor, LEDs e botões para monitoramento e controle de umidade.

## Funcionalidades

- Leitura de umidade utilizando o sensor DHT11
- Definição de limite de umidade através de botões
- Indicação visual utilizando LEDs:
  - LED verde → umidade abaixo do limite
  - LED vermelho → umidade acima do limite
- Movimentação automática do servo motor quando a umidade aumenta ou diminui
- Exibição de informações no monitor serial
- Sistema não bloqueante utilizando `millis()` para leitura periódica do sensor

---

# Componentes Utilizados

- Arduino Uno
- Sensor DHT11
- Servo Motor
- LED Verde
- LED Vermelho
- 2 Botões
- Resistores
- Jumpers
- Protoboard

---

# Ligações dos Pinos

| Componente        | Pino Arduino |
|------------------|--------------|
| DHT11            | 2            |
| Servo Motor      | 3            |
| Botão Diminuir   | 4            |
| Botão Aumentar   | 5            |
| LED Verde        | 6            |
| LED Vermelho     | 7            |

---

# Bibliotecas Necessárias

Instalar as seguintes bibliotecas na IDE Arduino:

- `DHT sensor library`
- `Servo`

---

# Funcionamento

## Controle de Umidade

O sistema realiza a leitura da umidade a cada 2 segundos utilizando o sensor DHT11.

O valor lido é comparado com um limite configurável.

---

## Ajuste do Limite

Os botões permitem alterar o limite de umidade:

- Botão aumentar → adiciona 5%
- Botão diminuir → reduz 5%

Limites:
- mínimo: 0%
- máximo: 100%

O valor atualizado é exibido no monitor serial.

---

## Controle dos LEDs

### Umidade abaixo do limite
- LED Verde ligado
- LED Vermelho desligado

### Umidade acima do limite
- LED Vermelho ligado
- LED Verde desligado

---

## Movimento do Servo Motor

O servo reage às mudanças de umidade:

### Umidade aumentou
- Servo move para 30°
- Retorna para 90°

### Umidade diminuiu
- Servo move para 150°
- Retorna para 90°

---

# Estrutura do Código

## setup()

Responsável por:
- inicializar comunicação serial
- iniciar sensor DHT11
- configurar pinos
- posicionar servo em 90°

---

## loop()

Executa continuamente:
1. leitura dos botões
2. atualização do limite
3. leitura periódica do DHT11
4. controle do servo
5. controle dos LEDs
6. exibição de dados no serial monitor

---

# Exemplo de Saída no Serial Monitor

```txt
Umidade atual: 78%
Limite atual: 75%
Umidade acima do limite
----------------
```

---

# Possíveis Melhorias

- Uso de display LCD/OLED
- Controle automático de ventilação
- Integração com IoT
- Armazenamento de histórico
- Substituição dos delays restantes por lógica totalmente não bloqueante

---

# Autor

Arthur Rosa dos santos