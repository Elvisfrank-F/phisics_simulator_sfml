#include <SFML/Graphics.hpp>
#include <iostream>
#include <map>
#include <TGUI/TGUI.hpp>
#include <TGUI/Backend/SFML-Graphics.hpp>
#include <sstream>
#include <iomanip>

std::map<std::string, bool> detectarLadoColisao(sf::FloatRect blocoBounds1, sf::FloatRect blocoBounds2);

int main(void){

    sf::RenderWindow win(sf::VideoMode(1900,700), "Gravidade");

    win.setFramerateLimit(240);

    sf::CircleShape bola(20);
    sf::RectangleShape bloco(sf::Vector2f(300.f, 100.f));
    sf::RectangleShape eixoX(sf::Vector2f(5000.f, 5.f));
     sf::RectangleShape eixoY(sf::Vector2f(5.f, 5000.f));

     //componentes físicas da bola

     float massa = 20; //em kg


     //componentes físicos do cenário

     float velocidadeY = 0;
    float velocidadeX = 0.f;
    float gravidade = 980.f;

    float escala = 100.f;
    float g = 9.81 * escala;

    float cAtrito = 0.5;


      float desaceleracaoForcaAtrito = (cAtrito * g);

    //
    
    eixoX.setOrigin(
      
        eixoX.getSize().x /2,
        eixoX.getSize().y/2
        
    );

     eixoY.setOrigin(
      
        eixoY.getSize().x /2,
        eixoY.getSize().y/2
        
    );
    
    bloco.setPosition(200, 500);

    bola.setPosition(600,300);
    bola.setOrigin(20,20);
    eixoX.setPosition(bola.getPosition());
    eixoY.setPosition(bola.getPosition());

    

    //criar checkbox com gui

    tgui::Gui gui(win);

    auto slider = tgui::Slider::create(0,10000);
    slider->setSize(300, 20);
    slider->setPosition(20,60);
    slider->setValue(980);

    gui.add(slider);

   

    //adicionar texto

    auto label = tgui::Label::create("Gravidade: 9.80 m/s²");
    label->setPosition(20,20);
    label->setTextSize(30);
    
label->getRenderer()->setTextColor(tgui::Color::White);
label->getRenderer()->setOpacity(1);


    gui.add(label);

     slider->onValueChange([&](float value){

        std::ostringstream ss;
        ss<< std::fixed << std::setprecision(2) << value / 100;

        label->setText("Gravidade: " + ss.str() + "m/s²");
        
    });

    //adicionar checkbox grid

    bool ativGrid = false;

    auto checkboxGrid = tgui::CheckBox::create();
    checkboxGrid->setPosition(20,120);
    checkboxGrid->setText("Ativar grid");

    gui.add(checkboxGrid);

    checkboxGrid->onChange([&](bool checked){

        if(checked){
        std::cout<<"Grid ativado\n";
        ativGrid = true;
        }
        else {
         std::cout<<"Grid Desativado\n";
         ativGrid = false;
        }

        std::cout.flush();

    });

    checkboxGrid->setTextSize(30);
    checkboxGrid->getRenderer()->setTextColor(tgui::Color::White);

    //adicionar checkbox atrito

    bool ativAtrito = false;
  

    auto checkboxAtrito = tgui::CheckBox::create();
    checkboxAtrito->setPosition(20,160);
    checkboxAtrito->setText("Ativar atrito");

    gui.add(checkboxAtrito);

    checkboxAtrito->onChange([&](bool checked){
        ativAtrito = checked;
    });

    checkboxAtrito->setTextSize(30);
    checkboxAtrito->getRenderer()->setTextColor(tgui::Color::White);

    //slider da coeficiente de atrito

    auto sliderCAT = tgui::Slider::create(0,1000);
    sliderCAT->setSize(300, 20);
    sliderCAT->setPosition(20,240);
    sliderCAT->setValue(10);

    gui.add(sliderCAT);

    auto labelCAT = tgui::Label::create("Coeficiente de atrito: 10");
    labelCAT->setPosition(20, 200),
    labelCAT->setTextSize(30);
    labelCAT->getRenderer()->setTextColor(tgui::Color::White);
    labelCAT->getRenderer()->setOpacity(1);

    gui.add(labelCAT);

    sliderCAT->onValueChange([&](float value){

        std::ostringstream ss;
        ss << std::fixed << std::setprecision(2) << value/100;

        labelCAT->setText("Coeficiente de atrito: " + ss.str());

        cAtrito = value / 100;
        desaceleracaoForcaAtrito = cAtrito * g;

    });









    //calcualr velocidade do mouse para simular fisica do lançamento vertical

    sf::Vector2f lastMousePos;
    sf::Vector2f mouseVelocity;

    

    

    bool nochao = false;
    bool arrastando = false; //variavel que guarda se o mouse está ou não arrastando o player
    std::map<std::string, bool> colisionX; // objeto que guarda as colisions com alguma coisa
    std::map<std::string, bool>colisionDefault = { 

        {"left", false},
        {"right", false},
        {"top", false},
        {"bottom", false}

    };

    colisionX = colisionDefault;

    sf::Clock clock;

    while(win.isOpen()){

        float dt = clock.restart().asSeconds(); //calcular o tgempo, simular fisica independente do fps

        sf::Event event;
        while(win.pollEvent(event)){

            gui.handleEvent(event);

            if(event.type == sf::Event::Closed){
                win.close();

            }

            if(event.type == sf::Event::Resized){

                sf::FloatRect visibleArea(0,0, event.size.width, event.size.height);
                win.setView(sf::View(visibleArea));

            }

            //

            if(event.type == sf::Event::MouseButtonPressed){

                if(event.mouseButton.button == sf::Mouse::Left){



                sf::Vector2i pos = sf::Mouse::getPosition(win);
                lastMousePos = win.mapPixelToCoords(pos);
                sf::Vector2f posWorld = win.mapPixelToCoords(pos);

                if(bola.getGlobalBounds().contains(posWorld)) {
                    arrastando = true;
                }

                }
            }

            if(event.type == sf::Event::MouseButtonReleased) {

                if(event.mouseButton.button == sf::Mouse::Left) {
                    
                    
                      if(arrastando){
                         velocidadeX = mouseVelocity.x;
                    velocidadeY = mouseVelocity.y;
                      }
                   

                    arrastando = false;

                }

            }

        }

          if(sf::Keyboard::isKeyPressed(sf::Keyboard::D) && !colisionX["left"]){
                            bola.move(600 * dt, 0);
                            velocidadeX = 0;
                        }

          if(sf::Keyboard::isKeyPressed(sf::Keyboard::A) && !colisionX["right"]){
                            bola.move(-600 * dt, 0);
                            velocidadeX = 0;
                        }

            if(sf::Keyboard::isKeyPressed(sf::Keyboard::Space) && nochao){
                velocidadeY = -800.f;
                bola.move(0, velocidadeY * dt);
                nochao = false;
            }

//eixo seguir a bola

eixoX.setPosition(bola.getPosition());

eixoY.setPosition(bola.getPosition());



//colisão




if(bola.getGlobalBounds().intersects(bloco.getGlobalBounds())){
    // std::cout<<"Colidiu\n";
    // 
   // bloco.setFillColor(sf::Color::Red);

    std::map<std::string, bool> retorno = detectarLadoColisao(bola.getGlobalBounds(), bloco.getGlobalBounds());
    colisionX = retorno; 

    if(retorno["left"]) {
        std::cout<<"Colidiu left\n";
        bloco.setFillColor(sf::Color::Blue);
        bola.setPosition(bola.getPosition().x, bola.getPosition().y);


    }
    else if(retorno["right"]){
        std::cout<<"Colidiu right\n";
        bloco.setFillColor(sf::Color::Red);
         bola.setPosition(bola.getPosition().x, bola.getPosition().y);

    }
    else if(retorno["top"]){
        std::cout<<"Colidiu top\n";
        bloco.setFillColor(sf::Color::Yellow);
        bola.setPosition(bola.getPosition().x, bola.getPosition().y);
        nochao = true;
        velocidadeY = 0;

    }
    else if(retorno["bottom"]){
        std::cout<<"Colidiu bottom\n";
        bloco.setFillColor(sf::Color::Green);
         bola.setPosition(bola.getPosition().x, bola.getPosition().y);
          velocidadeY = 0;

    }

    std::cout.flush();


}else {
    //if(nochao) velocidadeX = 600.f;
  colisionX = colisionDefault;
  velocidadeY += gravidade * dt;
}




//acompanhar o mouse



if(arrastando){

    sf::Vector2i pos_mouse = sf::Mouse::getPosition(win);
sf::Vector2f cords_mouse = win.mapPixelToCoords(pos_mouse);

mouseVelocity = (cords_mouse - lastMousePos) /dt;

lastMousePos = cords_mouse;


    if(colisionX["left"]) {
       // std::cout<<"Colidiu left\n";
       // bloco.setFillColor(sf::Color::Blue);
        bola.setPosition(bola.getPosition().x, bola.getPosition().y);
         velocidadeY += gravidade * dt;


    }
    else if(colisionX["right"]){

       // std::cout<<"Colidiu right\n";
       // bloco.setFillColor(sf::Color::Red);
         bola.setPosition(bola.getPosition().x, bola.getPosition().y);
          velocidadeY += gravidade * dt;

    }
    else if(colisionX["top"]){
       // std::cout<<"Colidiu top\n";
       // bloco.setFillColor(sf::Color::Yellow);
        bola.setPosition(bola.getPosition().x, bola.getPosition().y);
        nochao = true;
        velocidadeY = 0;
         velocidadeY += gravidade * dt;

    }
    else if(colisionX["bottom"]){
       // std::cout<<"Colidiu bottom\n";
       // bloco.setFillColor(sf::Color::Green);
         bola.setPosition(bola.getPosition().x, bola.getPosition().y);
          velocidadeY = 0;

    }else {
    bola.setPosition(cords_mouse);
velocidadeY = 0;
    }





}







            


      

float novoY = bola.getPosition().y + velocidadeY * dt;
float novoX = bola.getPosition().x + velocidadeX * dt;

if(ativAtrito && nochao){

    if(velocidadeX > 0){
    velocidadeX -= desaceleracaoForcaAtrito * dt;
    if(velocidadeX<0) velocidadeX = 0;
}
else if(velocidadeX < 0){
    velocidadeX += desaceleracaoForcaAtrito * dt;
    if(velocidadeX>0) velocidadeX = 0;
}


    
}




float chao = 10;
sf::Vector2u size = win.getSize();

float limiteChao = size.y - chao - bola.getRadius();
float limiteDir = size.x - bola.getRadius();
float limiteEsq = 0 + bola.getRadius();
float limiteTeto = 0 + bola.getRadius();

//bola para no chão

if(novoY > limiteChao){
    novoY = limiteChao;
     velocidadeY = -velocidadeY * 0.3;
    nochao = true;
}

if(novoY <= limiteTeto){
     velocidadeY = -velocidadeY * 0.5;
    novoY = limiteTeto;
    bola.setPosition(bola.getPosition().x, novoY);
}

bola.setPosition(novoX, novoY);

//bola parar nos cantos


if(novoX > limiteDir){
    novoX = limiteDir;
    bola.setPosition(novoX, bola.getPosition().y);
    velocidadeX = -velocidadeX * 0.6; //perde 60% da velocidade ao colidir
}

if(novoX <= limiteEsq){
    novoX = limiteEsq;
    bola.setPosition(novoX, bola.getPosition().y);
     velocidadeX = -velocidadeX * 0.6; //perde 60% da velocidade ao colidir
}




        win.clear();
        win.draw(bola);
        win.draw(bloco);

        if(ativGrid){
        win.draw(eixoX);
        win.draw(eixoY);
        }else {

        }
        
        gui.draw();
        win.display();
    }

}


std::map<std::string, bool> detectarLadoColisao(sf::FloatRect blocoBounds1, sf::FloatRect blocoBounds2){

    std::map<std::string, bool> colision;

    colision.insert({"left", false});
    colision.insert({"right", false});
    colision.insert({"top", false});
    colision.insert({"bottom", false});

float bolaCentroX = blocoBounds1.left + blocoBounds1.width / 2;
float bolaCentroY = blocoBounds1.top + blocoBounds1.height / 2;

float blocoCentroX = blocoBounds2.left + blocoBounds2.width / 2;
float blocoCentroY = blocoBounds2.top + blocoBounds2.height / 2;

float dx = bolaCentroX - blocoCentroX;
float dy = bolaCentroY - blocoCentroY;

float overlapX = (blocoBounds1.width/2 + blocoBounds2.width/2) - std::abs(dx);
float overlapY = (blocoBounds1.height/2 + blocoBounds2.height/2) - std::abs(dy);

if(overlapX < overlapY) {

    if(dx > 0){
       // std::cout<<"Colidiu pela direita";
        colision["right"] = true;
    }
    else {
        //std::cout<<"Colidiu pela esquerda";
         colision["left"] = true;
    }

}
 else {

    if(dy > 0){
        //std::cout<<"Colidiu por baixo";
         colision["bottom"] = true;
    }
    else {
       // std::cout<<"Colidiu por cima";
         colision["top"] = true;
    }

}

return colision;

}







