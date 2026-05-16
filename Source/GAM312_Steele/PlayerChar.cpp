// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerChar.h"

// Sets default values
APlayerChar::APlayerChar()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	//Initial setup of the camera component
	PlayerCamComp = CreateDefaultSubobject<UCameraComponent>(TEXT("First Person Cam"));
	//Attaches the camera component to the head of the mesh.
	PlayerCamComp->SetupAttachment(GetMesh(), "head");
	//Allows the camera to turn.
	PlayerCamComp->bUsePawnControlRotation = true;



}

// Called when the game starts or when spawned
void APlayerChar::BeginPlay()
{
	Super::BeginPlay();

	FTimerHandle StatsTimerHandle;

	GetWorld()->GetTimerManager().SetTimer(StatsTimerHandle, this, &APlayerChar::DecreaseStats, 2.0f, true);

	
}

// Called every frame
void APlayerChar::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void APlayerChar::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	//Sets up the MoveForward event and creates the call to the MoveForward function
	PlayerInputComponent->BindAxis("MoveForward", this, &APlayerChar::MoveForward);
	//Sets up the MoveRight event and creates the call to the MoveRight function
	PlayerInputComponent->BindAxis("MoveRight", this, &APlayerChar::MoveRight);
	//Sets up the LookUp event and adds the pitch value from the controller input
	PlayerInputComponent->BindAxis("LookUp", this, &APlayerChar::AddControllerPitchInput);
	//Sets up the Turn event and adds the yaw value from the controller input
	PlayerInputComponent->BindAxis("Turn", this, &APlayerChar::AddControllerYawInput);
	//Sets up half of the JumpEvent and creates the call to the StartJump function
	PlayerInputComponent->BindAction("JumpEvent", IE_Pressed, this, &APlayerChar::StartJump);
	//Sets up the other half of the JumpEvent and creates the call to the StopJump function
	PlayerInputComponent->BindAction("JumpEvent", IE_Released, this, &APlayerChar::StopJump);



}

void APlayerChar::MoveForward(float axisValue)
{
	//Creates a local variable that binds the movement to the X axis.
	FVector Direction = FRotationMatrix(Controller->GetControlRotation()).GetScaledAxis(EAxis::X);
	//Calls the AddMovementInput function and passes in the local variable as well as the value being passed in from the controller input.
	AddMovementInput(Direction, axisValue);
}

void APlayerChar::MoveRight(float axisValue)
{
	//Creates a local variable that binds the movement to the Y axis
	FVector Direction = FRotationMatrix(Controller->GetControlRotation()).GetScaledAxis(EAxis::Y);
	//Calls the AddMovementInput function and passes in the local variable as well as the value being passed in from the controller input.
	AddMovementInput(Direction, axisValue);
}

void APlayerChar::StartJump()
{
	//Utilizes the Unreal jump function and sets it to true to start jumping
	bPressedJump = true;
}

void APlayerChar::StopJump()
{
	//Utilizes the Unreal jump function and sets it to false to stop jumping
	bPressedJump = false;
}

void APlayerChar::FindObject()
{
	/*Unused function in the current state of the game.
	* TODO: will need to add function definition for the second stepping stone.
	*/
}

void APlayerChar::SetHealth(float amount)
{
	if (Health + amount < 100)
	{
		Health = Health + amount;
	}
}

void APlayerChar::SetHunger(float amount)
{
	if (Hunger + amount < 100)
	{
		Hunger = Hunger + amount;
	}
}

void APlayerChar::SetStamina(float amount)
{
	if (Stamina + amount < 100)
	{
		Stamina = Stamina + amount;
	}
}

void APlayerChar::DecreaseStats()
{
	if (Hunger > 0)
	{
		SetHunger(-1.0f);
	}

	SetStamina(10.0f);

	if (Hunger <= 0)
	{
		SetHealth(-3.0f);
	}
}

