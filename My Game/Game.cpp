/// \file Game.cpp
/// \brief Code for the game class CGame.

#include "Game.h"

#include "GameDefines.h"
#include "Renderer.h"
#include "ComponentIncludes.h"

/// Delete the renderer and the object manager.

// Load the sounds from the sound settings XML file.
CGame::~CGame(){
  delete m_pRenderer;
  delete m_pObjectManager;
} //destructor

void CGame::LoadSounds(){
     m_pAudio->Load((UINT)eSound::Beep, "beep");
     m_pAudio->Load((UINT)eSound::Boop, "boop");
     m_pAudio->Load((UINT)eSound::Crunch, "crunch");
     m_pAudio->Load((UINT)eSound::Buzz, "buzz");
     m_pAudio->Load((UINT)eSound::Launch, "launch");
} //LoadSounds

/// Initialize the renderer and the object manager, load 
/// images and sounds, and begin the game.

void CGame::Initialize(){
  m_pRenderer = new CRenderer; 
  int num_sprites = static_cast<int>(eSprite::Size);
  m_pRenderer->Initialize(num_sprites); 
  m_pRenderer->LoadImages(); //load images from xml file list

  m_pObjectManager = new CObjectManager; //set up object manager 
  m_pAudio->Initialize((UINT)eSound::Size); //load the sounds for this game

  LoadSounds();

  BeginGame();
} //Initialize

/// Release all of the DirectX12 objects by deleting the renderer.

void CGame::Release(){
  delete m_pRenderer;
  m_pRenderer = nullptr; //for safety
} //Release

/// Ask the object manager to create the game objects.

void CGame::CreateObjects(){
  m_pPaddle = m_pObjectManager->create(eSprite::Paddle, 
    Vector2(m_vWinCenter.x, 32)); //the paddle

  //bricks

  float w, h; //sprite width and height
  m_pRenderer->GetSize(eSprite::Brick, w, h); //get sprite dimensions
  Vector2 vStartPos(w/2, m_nWinHeight - h/2); //start position of row

  for(int i=0; i<5; i++){ //one row per iteration
    Vector2 vPos(vStartPos); //position of leftmost brick in row
    if(i & 1)vPos.x -= w/2; //offset odd rows by half a brick

    while(vPos.x <= m_nWinWidth + w/2){ //fill the row
      m_pObjectManager->create(eSprite::Brick, vPos); //lay a brick
      vPos.x += w; //move right
    } //while

    vStartPos.y -= h; //move down for next row
  } //for
} //CreateObjects

/// Call this function to start a new game. This
/// should be re-entrant so that you can restart a
/// new game without having to shut down and restart the
/// program, but it's moot here. All we really need
/// to do is clear any old objects out of the object manager
/// and create some new ones.

void CGame::BeginGame(){  
  m_pObjectManager->clear(); //clear old objects
  CreateObjects(); //create new objects 
  m_bBallInPlay = false; //no ball in play yet
} //BeginGame

/// Poll the keyboard state and respond to the
/// key presses that happened since the last frame.

void CGame::KeyboardHandler(){
  m_pKeyboard->GetState(); //get current keyboard state 
  
  if(m_pKeyboard->TriggerDown(VK_RIGHT))
    m_pPaddle->SetSpeed(350.0f);

  if(m_pKeyboard->TriggerUp(VK_RIGHT))
    m_pPaddle->SetSpeed(0.0f);

  if(m_pKeyboard->TriggerDown(VK_LEFT))
    m_pPaddle->SetSpeed(-350.0f);

  if(m_pKeyboard->TriggerUp(VK_LEFT))
    m_pPaddle->SetSpeed(0.0f);
  
  if(m_pKeyboard->TriggerDown(VK_SPACE))
    if(!m_bBallInPlay){
      float theta = 3*XM_PI/8 + m_pRandom->randf()*XM_PI/4;

      if(theta <= XM_PI/2 && theta > 7*XM_PI/16)
        theta -= XM_PI/16;
      else if(theta > XM_PI/2 && theta < 9*XM_PI/16)
        theta += XM_PI/16;

      const Vector2 vel(Vector2(cos(theta), sin(theta)));
      const Vector2 pos(m_vWinCenter.x, 64.0f);

      m_pObjectManager->create(eSprite::Ball, pos, 500.0f*vel);
      m_bBallInPlay = true;
      m_pAudio->play((UINT)eSound::Launch);
    } //if
  
  if(m_pKeyboard->TriggerUp(VK_RETURN))
    BeginGame();
} //KeyboardHandler

/// Ask the object manager to draw the game objects. The renderer
/// is notified of the start and end of the frame so
/// that it can let Direct3D do its pipelining jiggery-pokery.

void CGame::RenderFrame(){
  m_pRenderer->BeginFrame();
    m_pRenderer->Draw(eSprite::Background, m_vWinCenter); //draw background
    m_pObjectManager->draw(); 
  m_pRenderer->EndFrame();
} //RenderFrame

/// Handle keyboard input, move the game objects and render 
/// them in their new positions and orientations. Notify the 
/// audio player at the start of each frame so that it can 
/// prevent multiple copies of a sound from starting on the
/// same frame. Notify the timer of the start and end of the
/// frame so that it can calculate frame time. 

void CGame::ProcessFrame(){
  KeyboardHandler(); //handle keyboard input
  m_pAudio->BeginFrame(); //notify audio player that frame has begun
  
  m_pTimer->Tick([&](){ 
    m_pObjectManager->move(); //move all objects
  });

  RenderFrame(); //render a frame of animation
} //ProcessFrame