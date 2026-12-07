#include "StateGameObject.h"
#include "./AI/StateMachines/StateMachine.h"
#include "./Physics/PhysicsObject.h"

using namespace NCL;
using namespace CSC8503;

StateGameObject::StateGameObject() {
	counter = 0.0f;
	stateMachine = new StateMachine();
	

	StateUpdateFunction stateA = [&](float dt, bool justEntered) -> void
		{
			this->MoveLeft(dt);
		};
		
	

	StateUpdateFunction stateB = [&](float dt, bool justEntered) -> void
		 {
		this -> MoveRight(dt);
		}
	;
	
	int stA = stateMachine -> AddState(stateA);
	int stB = stateMachine -> AddState(stateB);



	stateMachine -> AddTransition(stA, stB,
			[&]() -> bool
	{
		return this -> counter > 3.0f;
	}
	);
	
	stateMachine -> AddTransition(stB, stA,
			[&]() -> bool
			{
				return this -> counter < 0.0f;
			}
	);
	
}

StateGameObject::~StateGameObject() {
	delete stateMachine;
}

void StateGameObject::Update(float dt) {
	stateMachine -> Update(dt);
}

void StateGameObject::MoveLeft(float dt) {
	GetPhysicsObject() -> AddForce({ -100 , 0 , 0 });
	counter += dt;

}

void StateGameObject::MoveRight(float dt) {
	GetPhysicsObject() -> AddForce({ 100 , 0 , 0 });
	counter -= dt;
}