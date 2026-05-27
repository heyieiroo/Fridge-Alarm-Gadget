# Proiect ED: Monitorizare frigider
#### Realizat de Patras Ionut-Marcelin

## 1. Functionalitatea Practica
Acest proiect implementeaza un sistem de avertizare si monitorizare pentru un frigider. Sistemul proceseaza date de la doi senzori si un buton si controleaza trei periferice de iesire.

**Functii implementate:**
* **Procesarea datelor:** Tensiunea inregistrata de senzorul de temperatura (TMP36) este transformata in grade Celsius prin intermediul codului si afisata pe un ecran LCD I2C.
* **Controlul iluminatului:** Un senzor digital de detectie a miscarii (PIR) observa cand usa este deschisa (si persoana ridica ceva din frigider) si aprinde un strip LED (NeoPixel WS2812B) pentru a lumina interiorul.
* **Alarma inteligenta:** Daca temperatura interioara trece de limita de 8 grade Celsius pentru un timp prestabilit de un minut, sistemul activeaza un buzzer piezo care practic inseamna ca ori usa a fost lasata deschisa ori alimentarea cu putere a frigiderului a fost intrerupta.
* **Optiunea "Snooze":** S-a integrat un buton digital(Pushbutton) pentru a opri temporar alarma sonora pana la urmatoarea abatere a temperaturii. Functie utila pe durata curatarii frigiderului.

---

## 2. Identificarea Parametrilor Componentelor

### Unitatea Centrala (Microcontroller-ul)
Placa de dezvoltare Arduino Uno se bazeaza pe microcontroller-ul ATmega328P. Din datasheet-ul oficial am putut sa extragem:
* **Tensiune de alimentare:** 2,7 - 5,5V.
* **Frecventa nominala:** Pana la 20 MHz

Microcontroller-ul este alimentat pentru-un stabilizator de tensiune intern la 5V si ruleaza la o frecventa de 16Mhz, dupa ceasul integrat.



### Parametrii Senzorilor si ai Perifericelor

| Componenta | Tip Semnal | Tensiune Alimentare | Consum Maxim Estimat |
| :--- | :--- | :--- | :--- |
| **TMP36** (Senzor Temp.) | Analogic | 2.7V - 5.5V | 0.05 mA |
| **PIR** (Senzor Miscare) | Digital | 3V - 6V | 0.05 mA |
| **Pushbutton** | Digital | 5V | ~0.1 mA |
| **LCD 16x2 I2C** | Digital (I2C) | 5V | 25 mA |
| **Buzzer Piezo ABI-022-RC** | Digital (PWM) | 5V - 15V | 15 mA |
| **NeoPixel WS2812B** | Digital | 5V | 60 mA / celula (la intensitate maxima) |

### Analiza Compatibilitatii Electrice
Am ales toate instrumentele incat sa fie toate compatibile una cu alta la o tensiune de 5V. Astfel, placa nu va emite tensiuni care sa distruga senzorii, iar senzorii nu vor suprasolicita pinii de intrare ai placii.

---

## 3. Calcule de Consum si Management Energetic

### Calculul Consumului Maxim
Pentru a garanta functionarea in cel mai solicitant scenariu, analizam momentul in care tot sistemul este activ: senzorii masoara, ecranul este pornit, LED-urile sunt aprinse si buzzer-ul suna.
Am optat pentru a reduce luminozitatea celor 10 celule NeoPixel la jumatate pentru a reduce consumul de la 60 mA la 30 mA per celula.

### Consumul:

* intern al placii Arduino: **50 mA**
* cumulat al senzorilor: **0.2 mA**
* ecranului LCD: **25 mA**
* buzzer-ului: **15 mA**
* iluminatului (10 LED-uri la 50% luminozitate, culoarea alba): **300 mA**

**Curent Maxim Total:** ~ 390.2 mA  
**Putere Maxima Totala (mW):** 5V * 390.2 mA = **~ 1951 mW**

### Configurarea Surselor de Alimentare
Sistemul trebuie sa ruleze alimentat de celule de 1,2 Volti, avand o capacitate de 2500 mAh.
* Pentru a stabiliza curentul la 5V, regulatorul de pe placa Arduino solicita o tensiune de intrare (pe pinul VIN) de minimum 7V.

* Astefel, este necesara utilizarea a **6 celule inseriate** pentru a atinge o tensiune cumulata de 7.2V, considerand tensiunea constanta in timpul descarcarii.

### Autonomia de Functionare
Folosind capacitatea bateriilor de 2500 mAh, exista doua scenarii:
* **Autonomie in sarcina maxima (Usa deschisa constant, alarma activa):**
  2500 mAh / 390.2 mA = **~6.4 ore**.
* **Autonomie in repaus (Usa inchisa, sistem de asteptare):**
  Fara LED-uri si fara buzzer, consumul scade la aproximativ 75 mA.
  2500 mAh / 75 mA = **~ 33.3 ore**.

### Optimizari Suplimentare Propuse
Pentru a mari autonomia bateriilor, se propun urmatoarele solutii:
1. Mentinerea limitarii luminozitatii din cod pentru banda LED (solutie deja functionala).
2. Aprinderea ecranului LCD doar atunci cand temperatura trece peste prag si/sau se detecteaza miscare, avand un efect de persistenta de, sa zicem, jumate de minut. 
3. Implementarea unei functii de **Sleep** nu doar pentru ecran dar si pentru microcontroller, setandu-l sa se "trezeasca" doar atunci cand senzorul de prezenta declanseaza o intrerupere hardware (Interrupt).
4. Inlocuirea platformei Arduino Uno cu o varianta mai eficienta (de exemplu, o placa fara modul USB activ permanent, capabila sa ruleze nativ la tensiuni mai mici).
5. O ultima modificare ar schimbarea senzorului de temperatura analog, TMP36, cu unul digital, precum DHT11. Aceasta schimbare nu este neaparat de optimizare dar trebuia implementata. (Nu am gasit DHT11 pe TinkerCAD)   

---

## 4. Structuri si imagini

### Structura Bloc a Proiectului

De mentionat ca Breadboard-ul din dreapta(cel cu senzorul de temperatura, senzorul de miscare si LED strip-ul) este facut sa fie in interiorul frigiderului, avand nevoie sa tragem numai 5 cabluri prin garnitura usii. Restul circuitului se poate asambla intr-o cutiuta si lipita ori in laterala, ori pe frigider.


### Circuitul oprit
<p align="center">
  <img src="images/circuit off.png" alt="circuit off" width="500">
</p>

<p align="center">
  <img src="images/schema circuit.png" alt="schema circuit" width="500">
</p>

<p align="center">
  <img src="images/Schema Bloc.png" alt="Schema Bloc" width="500">
</p>



### Dovada de Functionare

Link Tinkercad a proiectului: [Link](https://www.tinkercad.com/things/2k4D2uiRJGO-proiect-ed-alarma-frigider?sharecode=inOmrup9a-1D45CNaimi5jPeXZohH1Ub938UAymQKt8)

### Circuitul cu temperatura in norme, si nu detecteaza miscare(usa e inchisa).
<p align="center">
  <img src="images/Temp Ok, usa inchisa.png" alt="Temp Ok, usa inchisa" width="500">
</p>

### Circuitul cu temperatura in norme, si detecteaza miscare(usa e deschisa).
<p align="center">
  <img src="images/Temp Ok, usa deschisa.png" alt="Temp Ok, usa deschisa" width="500">
</p>

### Circuitul cu temperatura crescuta, si nu detecteaza miscare(usa e inchisa).
<p align="center">
  <img src="images/Temp High, usa inchisa.png" alt="Temp High, usa inchisa" width="500">
</p>

### Circuitul cu temperatura crescuta, si detecteaza miscare(usa e deschisa).
<p align="center">
  <img src="images/Temp High, usa deschisa.png" alt="Temp High, usa deschisa" width="500">
</p>

## Circuitul cu temperatura crescuta, usa inchisa, si dupa ce am apasat butonul de snooze.
<p align="center">
  <img src="images/Alarma oprita.png" alt="Alarma oprita" width="500">
</p>

