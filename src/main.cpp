#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

const int ledrojoauto=23;
const int ledamarilloauto=5;
const int ledverdeauto=18;
const int ledrojopeaton=33;
const int ledverdepeaton=32;
const int pulsador=13;
const int salto= 15;
const int buzzer=25;
const int notaPrimerpulso= 1000;
const int notaParpadeo= 2000;
const int anchoPantalla= 128;
const int altoPantalla= 64;
const int pinReset= -1;
const int direccionI2C= 0x3C;
unsigned long tiempobrillo=0;
int actautoRojo = 0;
int actautoAmarillo = 0;
int actautoVerde = 0;
int actpeatonRojo = 0;
int actpeatonVerde = 0;
int objautoRojo = 0;
int objautoAmarillo = 0;
int objautoVerde = 0;
int objpeatonRojo = 0;
int objpeatonVerde = 0;

Adafruit_SSD1306 display(anchoPantalla, altoPantalla, &Wire, pinReset);

void textoEspere() {
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(55,24);
  display.println("Espere");
}

void textoCruce() {
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(55,24);
  display.println("Cruce");
}

void dibujarPeatonQuieto(int cx, int cy) {
  display.fillCircle(cx, cy, 5, SSD1306_WHITE);

  display.fillRect(cx - 4, cy + 7, 9, 15, SSD1306_WHITE);

  display.drawLine(cx - 6, cy + 8, cx - 6, cy + 20, SSD1306_WHITE); 
  display.drawLine(cx + 6, cy + 8, cx + 6, cy + 20, SSD1306_WHITE); 

  display.fillRect(cx - 4, cy + 22, 3, 14, SSD1306_WHITE); 
  display.fillRect(cx + 2, cy + 22, 3, 14, SSD1306_WHITE); 
}

void dibujarPeatonCaminando(int cx, int cy) {

  display.fillCircle(cx, cy, 5, SSD1306_WHITE);

  display.drawLine(cx - 1, cy + 7, cx + 1, cy + 22, SSD1306_WHITE);
  display.drawLine(cx,     cy + 7, cx + 2, cy + 22, SSD1306_WHITE);
  display.drawLine(cx + 1, cy + 7, cx + 3, cy + 22, SSD1306_WHITE);

  display.drawLine(cx, cy + 9, cx - 9, cy + 16, SSD1306_WHITE);  
  display.drawLine(cx, cy + 9, cx + 9, cy + 14, SSD1306_WHITE);  

  display.drawLine(cx + 1, cy + 22, cx - 7, cy + 36, SSD1306_WHITE); 
  display.drawLine(cx + 2, cy + 22, cx - 6, cy + 36, SSD1306_WHITE); 

  display.drawLine(cx + 2, cy + 22, cx + 9, cy + 34, SSD1306_WHITE); 
  display.drawLine(cx + 3, cy + 22, cx + 10, cy + 34, SSD1306_WHITE); 
}


void actualizarbrillo() {
  if (millis() - tiempobrillo >= 10) {
    tiempobrillo = millis();

    // 1. Rojo Auto
    if (actautoRojo < objautoRojo) {
      actautoRojo += salto;
      if (actautoRojo > objautoRojo) {
        actautoRojo = objautoRojo;
      }
    } else if (actautoRojo > objautoRojo) {
      actautoRojo -= salto;
      if (actautoRojo < objautoRojo) {
        actautoRojo = objautoRojo;
      }
    }
    analogWrite(ledrojoauto, actautoRojo);

    // 2. Amarillo Auto
    if (actautoAmarillo < objautoAmarillo) {
      actautoAmarillo += salto;
      if (actautoAmarillo > objautoAmarillo) {
        actautoAmarillo = objautoAmarillo;
      }
    } else if (actautoAmarillo > objautoAmarillo) {
      actautoAmarillo -= salto;
      if (actautoAmarillo < objautoAmarillo) {
        actautoAmarillo = objautoAmarillo;
      }
    }
    analogWrite(ledamarilloauto, actautoAmarillo);

    // 3. Verde Auto
    if (actautoVerde < objautoVerde) {
      actautoVerde += salto;
      if (actautoVerde > objautoVerde) {
        actautoVerde = objautoVerde;
      }
    } else if (actautoVerde > objautoVerde) {
      actautoVerde -= salto;
      if (actautoVerde < objautoVerde) {
        actautoVerde = objautoVerde;
      }
    }
    analogWrite(ledverdeauto, actautoVerde);

    // 4. Rojo Peatón
    if (actpeatonRojo < objpeatonRojo) {
      actpeatonRojo += salto;
      if (actpeatonRojo > objpeatonRojo) {
        actpeatonRojo = objpeatonRojo;
      }
    } else if (actpeatonRojo > objpeatonRojo) {
      actpeatonRojo -= salto;
      if (actpeatonRojo < objpeatonRojo) {
        actpeatonRojo = objpeatonRojo;
      }
    }
    analogWrite(ledrojopeaton, actpeatonRojo);

    // 5. Verde Peatón
    if (actpeatonVerde < objpeatonVerde) {
      actpeatonVerde += salto;
      if (actpeatonVerde > objpeatonVerde) {
        actpeatonVerde = objpeatonVerde;
      }
    } else if (actpeatonVerde > objpeatonVerde) {
      actpeatonVerde -= salto;
      if (actpeatonVerde < objpeatonVerde) {
        actpeatonVerde = objpeatonVerde;
      }
    }
    analogWrite(ledverdepeaton, actpeatonVerde);
  }
}





void ponerautoen(bool rojo, bool amarillo, bool verde) {
  if(rojo==true) {
    objautoRojo= 255;
  }
  else {
    objautoRojo=0;
  }
  if(amarillo==true) {
    objautoAmarillo=255;
  }
  else {
    objautoAmarillo=0;
  }
  if(verde==true) {
    objautoVerde= 255;
  }
  else {
    objautoVerde=0;
  }
}

void ponerpeatonen(bool rojop, bool verdep) {
  if(rojop==true) {
    objpeatonRojo= 255;
  }
  else {
    objpeatonRojo=0;
  }
  if(verdep==true) {
    objpeatonVerde= 255;
  }
  else {
    objpeatonVerde=0;
  }
}

enum Estado{
  Reposo,
  Primerpulso,
  Autoamarillo,
  Peatonverde,
  Peatonparpadea,
};

Estado estadoactual=Reposo;
int contadorParpadeos= 0;
bool estadoverde= true;
bool sonidouno=false;
unsigned long tiempoinicial=0;
unsigned long tiempoPrimersonido=0;



void setup() {
  pinMode(ledrojoauto, OUTPUT);
  pinMode(ledamarilloauto, OUTPUT);
  pinMode(ledverdeauto, OUTPUT);
  pinMode(ledrojopeaton, OUTPUT);
  pinMode(ledverdepeaton, OUTPUT);
  pinMode(pulsador, INPUT_PULLDOWN);
  pinMode(buzzer, OUTPUT);
  if (!display.begin(SSD1306_SWITCHCAPVCC, direccionI2C)) {
    for (;;);}
  display.clearDisplay();
  textoEspere();
  dibujarPeatonQuieto(30,14);
  display.display();
   
}

void loop() {
  actualizarbrillo();
  switch(estadoactual) {
    case Reposo:
    ponerautoen(0,0,1);
    ponerpeatonen(1,0);
    if(digitalRead(pulsador)==HIGH) {
      tiempoinicial= millis();
      estadoactual= Primerpulso;
      tone(buzzer, notaPrimerpulso);
      sonidouno= true;
      tiempoPrimersonido=millis();
      display.clearDisplay();
    }
    break;        

    case Primerpulso:
    if(millis()-tiempoinicial >= 1000) {
      tiempoinicial= millis();
      estadoactual= Autoamarillo;
    }
    break;

    case Autoamarillo:
    ponerautoen(0,1,0);
    if(millis()-tiempoinicial >= 2000) {
      tiempoinicial= millis();
      estadoactual= Peatonverde;
      display.clearDisplay();
      textoCruce();
      dibujarPeatonCaminando(30,14);
      display.display();
    }
    break;

    case Peatonverde:
    ponerautoen(1,0,0);
    ponerpeatonen(0,1);
    if(millis()-tiempoinicial >= 5000) {
      tiempoinicial= millis();
      estadoactual= Peatonparpadea;
    }
    break;

    case Peatonparpadea:
    if(millis()-tiempoinicial >= 300) {
      tiempoinicial= millis();
      estadoverde= !estadoverde;
      ponerpeatonen(0, estadoverde);
      contadorParpadeos++;
      if(estadoverde==true) {
        tone(buzzer, notaParpadeo);
        display.clearDisplay();
        textoCruce();
        dibujarPeatonCaminando(30,14);
        display.display();
      }
      if(estadoverde==false) {
        noTone(buzzer);
        display.clearDisplay();
        display.display();
      }
      


      if(contadorParpadeos >= 6) {
      contadorParpadeos=0;
      estadoverde= true;
      estadoactual= Reposo;
      noTone(buzzer);
      display.clearDisplay();
      textoEspere();
      dibujarPeatonQuieto(30,14);
      display.display();
    }
    }
    break;
    }
  if(sonidouno==true && millis()-tiempoPrimersonido >= 200) {
    sonidouno =false;
    noTone(buzzer);
  }
  }