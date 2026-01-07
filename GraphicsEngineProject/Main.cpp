#include <string>
#include <cstdlib>
//{Base}
#include "BaseFiles/Window.h"
#include "BaseFiles/Core.h"
#include "BaseFiles/Shader.h"
#include "BaseFiles/PipelineState.h"
#include "BaseFiles/GamesEngineeringBase.h"
#include "MeshFiles/Plane.h"
//#include "MeshFiles/ScreenSpaceTriangle.h"
//{Mesh}
#include "MeshFiles/Cube.h"
#include "MeshFiles/Skybox.h"
#include "MeshFiles/Sphere.h"
#include "MeshFiles/StaticMesh.h"
#include "MeshFiles/AnimatedMesh.h"
#include "MeshFiles/Sandfloor.h"
#include "MeshFiles/GertsnerWave.h"
#include "MeshFiles/InstancedMesh.h"
#include "MeshFiles/SkyboxSphere.h"
#include "NPCFiles/DuckNPC.h"
#include "MeshFiles/ParticleSystem.h"
//{Player}
#include "PlayerFiles/PlayerCam.h"
//{Collision}
#include "BaseFiles/Collisionbox.h"


int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {

	Window win;
	win.create(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, "SEA CHICKEN");

	Core core;
	core.init(win.hwnd, WINDOW_WIDTH, WINDOW_HEIGHT);

	ShaderManager shaderManager;
	PSOManager psoManager;
	TextureManager textureManager;
	GamesEngineeringBase::Timer timer;
	float t = 0;

	//{CHANGE LEVEL / WAVES (1-3)}
	int level = 1;

	//{CAMERA}
	PlayerCam camera;

	//{SKYBOX}
	//skybox
	SkyboxSphere sky;
	sky.init(&core, &psoManager, &shaderManager, &textureManager, "Assets/Images/Skybox/Skybox.png", 100, 100, 1);

	//{PARTICLES}
	ParticleSystem bubbles;
	//80 bubbles particle sys
	bubbles.init(&core, &psoManager, &shaderManager, 80);
	 
	
	//ScreenSpaceTriangle triangle;
	//triangle.init(&core, &psoManager, &shaderManager);
	Plane plane;
	plane.init(&core, &psoManager, &shaderManager);
	Cube cube;
	cube.init(&core, &psoManager, &shaderManager);
	Sphere sphere;
	sphere.init(&core, &psoManager, &shaderManager, 100, 100, 10);
	Wave wave;
	wave.init(&core, &psoManager, &shaderManager, level);
	Sandfloor Sandfloor;
	Sandfloor.init(&core, &psoManager, &shaderManager);
	

	StaticMesh helicopter;
	helicopter.init(&core, &psoManager, &shaderManager, "Assets/Models/helicopter_001.gem");

	//StaticMesh tree;
	//tree.init(&core, &psoManager, &shaderManager, "Src/Assets/Models/acacia_003.gem");

	AnimatedMesh Dinosaur;
	Dinosaur.load(&core, &psoManager, &shaderManager, &textureManager, "Assets/Models/TRex.gem");

	AnimatedMesh Rooster;
	Rooster.load(&core, &psoManager, &shaderManager, &textureManager, "Assets/Models/Rooster-dark.gem");

	//Sphere sky;
	//sky.init(&core, &psoManager, &shaderManager, 100, 100, 10);

	//{DUCK NPC}
	//load duck mode at position (can change where duck spawn in)
	DuckNPC duck;
	duck.load(&core, &psoManager, &shaderManager, &textureManager, "Assets/Models/Duck-mixed.gem", Vec3(10.0f, 0.0f, 10.0f));


	//{INSTANCING SETUP FOR SEAWEED}
	//load seaweed model
	InstancedMesh seaweed;
	seaweed.init(&core, &psoManager, &shaderManager, &textureManager, "Assets/Models/Grass_Tall_Wild_01a.gem");

	//create matrices for seaweed instances
	int seaweedCount = 500;
	std::vector<Matrix> seaweedMatrices;

	Matrix seaweedMatrix;
	//same size as wave/plane  area
	float areaSize = 150.0f;
	
	//loop throughseaweed count
	for (int i = 0; i < seaweedCount; i++) {
		//set seaweed at random positions in the sea
		float x = ((float)rand() / RAND_MAX - 0.5f) * areaSize * 2.0f;
		float z = ((float)rand() / RAND_MAX - 0.5f) * areaSize * 2.0f;
		
		//size
		Matrix seaweedMatrixScale = Matrix::scaling(Vec3(3.0f, 10.0f, 3.0f));
		//apply random pos
		Matrix seaweedMatrixPos = Matrix::translation(Vec3(x, -0.5f, z));
		
		seaweedMatrix = seaweedMatrixScale * seaweedMatrixPos;
		seaweedMatrices.push_back(seaweedMatrix);
	}
	seaweed.initInstances(seaweedMatrices);


	//{CREATING MATRICES}
	Matrix planeMatrix;
	Matrix skyboxMatrix;
	Matrix sandfloorMatrix;
	Matrix waveMatrix;
	Matrix dinoMatrix;
	Matrix treeMatrix;
	Matrix heliMatrix;
	Matrix roosterMatrix;
	Matrix duckMatrix;
	Matrix duckScale;

	//{MATRICES ADJUSTMENTS}
	//Skybox
	//S+
	skyboxMatrix = Matrix::scaling(Vec3(500.0f, 500.0f, 500.0f));
	//Plane
	//S-
	planeMatrix = Matrix::scaling(Vec3(50.0f, 1.0f, 50.0f));
	sandfloorMatrix = Matrix::scaling(Vec3(50.0f, 10.0f, 50.0f)) * Matrix::translation(Vec3(0.0f, -4.0f, 0.0f));

	//Waves
	waveMatrix = Matrix::scaling(Vec3(50.0f, 1.0f, 50.0f));

	//Dino
	//S-
	dinoMatrix = Matrix::scaling(Vec3(0.01f, 0.01f, 0.01f));

	//Tree
	//S-
	treeMatrix = Matrix::scaling(Vec3(0.01f, 0.01f, 0.01f));

	//Heli
	//S-
	heliMatrix = Matrix::scaling(Vec3(0.01f, 0.01f, 0.01f));

	//Rooster
	roosterMatrix = Matrix::scaling(Vec3(0.04f, 0.04f, 0.04f));

	std::string state = "run";
	std::string roosterState = "swim idle";
	
	//Duck npc
	duckMatrix = Matrix::scaling(Vec3(0.04f, 0.04f, 0.04f));

	duckScale = Matrix::scaling(Vec3(0.04f, 0.04f, 0.04f));
	//{PLAYER SETUP}
	//fisrt pos
	Vec3 roosterPos = (0, 0, 0);

	//rooster rotation to rot w cam
	float roosterRotY = 0.0f;
	float rotSpeed = 0.002f;

	float playerSpeed = 5.0f;

	float maxDepth = 10.0f;
	float diveSpeedDown = 2.0f;
	float diveSpeedUp = 6.0f;
	float diveAmount = 0.0f;

	//{CAMERA SETUP}
	float prevMouseX = (float)win.mousex;
	float prevMouseY = (float)win.mousey;
	float centerWindowX = WINDOW_HEIGHT / 2;
	float centerWindowY = WINDOW_WIDTH / 2;

	//{END CONDITION}
	float gameEndtimer = 1.0f;
	bool gameEnded = false;
	//Runtime
	float runtime = 0;
	while (true) {
		core.beginFrame();
		float dt = timer.dt();
		t += dt;
		runtime += dt;

		win.processMessages();
		if (win.keys[VK_ESCAPE] == 1) break;
		
		core.beginRenderPass();

		//{CAMERA VALUES}
		Vec3 forward = camera.front;
		forward.y = 0;

		Vec3 right = camera.right;
		right.y = 0;

		float velocity = playerSpeed * dt;

		//{CHECK FOR COLLISIONS}
		//create boxes at pos of models
		boxC roosterBox = createBox(roosterPos, 2.0f, 2.0f, 2.0f);
		boxC duckBox = createBox(duck.duckPos, 2.0f, 2.0f, 2.0f);

		//check box overlap
		if (checkForCol(roosterBox, duckBox)) {
			gameEnded = true;			
		}

		if (gameEnded) {
			gameEndtimer -= dt;

			if (gameEndtimer <= 0.0f) {
				break;
			}
		}
		
		//{INPUT UPDATES}
		//move cam wasd
		bool moving = false;
		
		if (win.keys['W']) {
			roosterPos += forward * velocity;
			moving = true;
		}
		if (win.keys['A']) {
			roosterPos -= right * velocity;
			moving = true;
		}
		if (win.keys['S']) {
			roosterPos -= forward * velocity;
			moving = true;
		}
		if (win.keys['D']) {
			roosterPos += right * velocity;
			moving = true;
		}
		
		if (moving == true) {
			roosterState = "swim forward";
		}
		else {
			roosterState = "swim idle";
		}

		//Dive underwateer
		if (win.keys[VK_SHIFT]) {
			diveAmount -= diveSpeedDown * dt;
		}
		else {
			diveAmount += diveSpeedUp * dt;
		}
		

		//Clamp to max height and under max height
		if (diveAmount < -maxDepth) {
			diveAmount = -maxDepth;
		}
		if (diveAmount > 0) {
			diveAmount = 0;
		}

		
		//{WAVE POSITION UPDATES}
		// use to move obj w wave 
		//WAVES HEIGHT AT ROOSTER POS
		float roosterXwave = roosterPos.x / 50.0f;
		float roosterZwave = roosterPos.z / 50.0f;
		float waveHeight = wave.getWaveHVal(roosterXwave, roosterZwave, runtime);
		
		//WAVES HEIGHT AT DUCK POS
		float duckXwave = duck.duckPos.x / 50.0f;
		float duckZwave = duck.duckPos.z / 50.0f;
		float duckWaveHeight = wave.getWaveHVal(duckXwave, duckZwave, runtime);
		
		//{CAMERA UPDATES}
		//move cam rot
		float mouseX = win.mousex;
		float mouseY = win.mousey;

		float deltaX = mouseX - prevMouseX;
		float deltaY = mouseY - prevMouseY;

		prevMouseX = mouseX;
		prevMouseY = mouseY;

		camera.mouseM(deltaX, deltaY);
		camera.updateView(roosterPos, (float)WINDOW_WIDTH / (float)WINDOW_HEIGHT);

		//rooster rotatiion w cam
		roosterRotY += -deltaX * rotSpeed;
		roosterMatrix = Matrix::scaling(Vec3(0.04f, 0.04f, 0.04f));

		roosterMatrix = roosterMatrix * Matrix::rotationY(roosterRotY);


		//{MATRIX UPDATES}
		//World for rooster with camera offset (used to talk between roster & cam)
		Matrix roosterWorldM = Matrix::translation(roosterPos) * roosterMatrix;
		//duck matrix update

		

		Matrix duckLookAt = Matrix::lookAt(duck.duckPos, roosterPos, Vec3(0, 1, 0));
		duckMatrix = Matrix::translation(duck.duckPos) * duckScale;


		//FINAL ROOSTER POS
		roosterPos.y = waveHeight + diveAmount;
		//FINAL DUCK POS
		duck.duckPos.y = duckWaveHeight;
			
		//{UPDATE MODELS ANIM}
		//Model pass through to animatedmodel.h draw func
		//Dinosaur.update(state, dt);
		Rooster.update(roosterState, dt);
		duck.update(dt, roosterPos);
		bubbles.updateBubble(dt, roosterPos);

		//{DRAWING}
		//Per draw I now pass through view proj matrix as before was just doing this inside the class and making it spin
		//plane.draw(&core, &psoManager, &shaderManager, t, planeMatrix);
		//skybox.draw(&core, &psoManager, &shaderManager, t, skyboxMatrix, camera.vp);
		//skybox sphere first
		sky.draw(&core, &psoManager, &shaderManager, &textureManager, skyboxMatrix, camera.vp);

		//draw sand
		Sandfloor.draw(&core, &psoManager, &shaderManager, sandfloorMatrix, camera.vp);

		//draw seaweed
		seaweed.draw(&core, &psoManager, &shaderManager, &textureManager, camera.vp);

		//draw waves
		wave.draw(&core, &psoManager, &shaderManager, runtime, waveMatrix, camera.vp, camera.camPos);

		//draw bubbles
		bubbles.draw(&core, &psoManager, &shaderManager, camera.vp);

		//Dinosaur.draw(&core, &psoManager, &shaderManager, &textureManager, t, dinoMatrix);
		Rooster.draw(&core, &psoManager, &shaderManager, &textureManager, t, roosterWorldM, camera.vp);
		
		
		//Draw duck npc
		duck.draw(&core, &psoManager, &shaderManager, &textureManager, t, duckMatrix, camera.vp);

		//tree.draw(&core, &psoManager, &shaderManager, t, treeMatrix);
		//helicopter.draw(&core, &psoManager, &shaderManager, t, heliMatrix);
		
		core.finishFrame();


		if (win.keys[VK_ESCAPE]) {
			break;
		}
	}
	core.flushGraphicsQueue();
	return 0;
}
