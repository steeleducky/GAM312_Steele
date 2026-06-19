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

	//Sets the BuildingArray to 3 elements
	BuildingArray.SetNum(3);
	//Sets the ResourcesArray as having a size of 3 elements
	ResourcesArray.SetNum(3);
	//Sets the 0 index of ResourcesNameArray to Wood
	ResourcesNameArray.Add(TEXT("Wood"));
	//Sets the 1 index of ResourcesNameArray to Stone
	ResourcesNameArray.Add(TEXT("Stone"));
	//Set the 2 index of ResourcesNameArray to Berry
	ResourcesNameArray.Add(TEXT("Berry"));

}

// Called when the game starts or when spawned
void APlayerChar::BeginPlay()
{
	Super::BeginPlay();

	//Creates the timer handle and names it StatsTimerHandle
	FTimerHandle StatsTimerHandle;
	//Sets the timer to call DecreaseStats every 2 seconds
	GetWorld()->GetTimerManager().SetTimer(StatsTimerHandle, this, &APlayerChar::DecreaseStats, 2.0f, true);

	if (objWidget)
	{
		//Initiallizes both values within the widget to 0 for the start of the game.
		objWidget->UpdatebuildObj(0.0f);
		objWidget->UpdatematObj(0.0f);
	}
}

// Called every frame
void APlayerChar::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	playerUI->UpdateBars(Health, Hunger, Stamina);

	if (isBuilding)
	{
		if (spawnedPart)
		{
			FVector StartLocation = PlayerCamComp->GetComponentLocation();
			FVector Direction = PlayerCamComp->GetForwardVector() * 400.0f;
			FVector EndLocation = StartLocation + Direction;
			spawnedPart->SetActorLocation(EndLocation);

		}
	}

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
	//Sets up the interact functionality and creates the call to the FindObject function
	PlayerInputComponent->BindAction("Interact", IE_Pressed, this, &APlayerChar::FindResource);
	//Sets up the rotation functionality for building
	PlayerInputComponent->BindAction("RotPart", IE_Pressed, this, &APlayerChar::RotateBuilding);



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

void APlayerChar::FindResource()
{
	//Sets up the local variables needed to cast the line trace
	FHitResult HitResult;
	//StartLocation is simply the current location of the camera component
	FVector StartLocation = PlayerCamComp->GetComponentLocation();
	//Direction is 800 units from the camera component in the direction that the camera is facing.
	FVector Direction = PlayerCamComp->GetForwardVector() * 800.0f;
	//EndLocation is simply the starting location + the direction 
	FVector EndLocation = StartLocation + Direction;

	//Creates the collision queries to allow for collision detection of the line trace
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);
	QueryParams.bTraceComplex = true;
	QueryParams.bReturnFaceIndex = true;


	if (!isBuilding)
	{
		//Line trace if statement that takes in all of our local variables and sets the collision channel
		if (GetWorld()->LineTraceSingleByChannel(HitResult, StartLocation, EndLocation, ECC_Visibility, QueryParams))
		{
			//Checks to see that the HitResult is a valid AResource_M object
			AResources_M* HitResource = Cast<AResources_M>(HitResult.GetActor());
			//If statement that creates the need for stamina conservation
			if (Stamina > 5.0f)
			{

				//Checks to ensure that the HitResult is indeed a valid HitResource
				if (HitResource)
				{
					//assigns a local variable, hitName, with the name of the HitResource
					FString hitName = HitResource->resourceName;
					//assigns a local variable resourceValue with the amount of the HitResource
					int resourceValue = HitResource->resourceAmount;

					//subtracts the resourceAmount from the totalResource of the HitResource
					HitResource->totalResource = HitResource->totalResource - resourceValue;
					//Checks to ensure there are still available resources within the actor.
					if (HitResource->totalResource > resourceValue)
					{
						//Calls the GiveResource function, passing in the values for resourcesValue and hitName
						GiveResource(resourceValue, hitName);
						//Adds the resourceValue to matsCollected
						matsCollected = matsCollected + resourceValue;
						//Updates the widget with the new value for matsCollected through the use of the UpdatematObj function
						objWidget->UpdatematObj(matsCollected);

						//Prints a debug message on the screen
						check(GEngine != nullptr);
						GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, TEXT("Resource Collected"));

						//Spawns the hitDecal in the world
						UGameplayStatics::SpawnDecalAtLocation(GetWorld(), hitDecal, FVector(10.0f, 10.0f, 10.0f), HitResult.Location, FRotator(-90, 0, 0), 2.0f);

						//Decreases stamina by 5 for each successful hit on a resource
						SetStamina(-5.0f);
					}
					else
					{
						//Destroys the resource actor when all available resources have been extracted
						HitResource->Destroy();
						//Prints another debug message to tell the player that the resource has been depleted
						check(GEngine != nullptr);
						GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, TEXT("Resource Depleted"));
					}
				}
	
	
			}
		}
	}

	else
	{
		isBuilding = false;
		//Adds 1 to the objectBuilt variable if an object is built
		objectsBuilt = objectsBuilt + 1.0f;
		//Updates the objWidget through the UpdatebuildObj function with the new value for objectsBuilt
		objWidget->UpdatebuildObj(objectsBuilt);
	}

}

void APlayerChar::SetHealth(float amount)
{
	//Can add or subtract from health.
	if (Health + amount < 100)
	{
		Health = Health + amount;
	}
	else
	{
		Health = 100;
	}
}

void APlayerChar::SetHunger(float amount)
{
	//Can add or subtract from hunger
	if (Hunger + amount < 100)
	{
		Hunger = Hunger + amount;
	}
	else
	{
		Hunger = 100;
	}
}

void APlayerChar::SetStamina(float amount)
{
	//Can add or subtract from Stamina
	if (Stamina + amount < 100)
	{
		Stamina = Stamina + amount;
	}
	else
	{
		Stamina = 100;
	}
}

void APlayerChar::DecreaseStats()
{
	if (Hunger > 0)
	{
		SetHunger(-2.0f);
	}

	SetStamina(10.0f);

	if (Hunger <= 0)
	{
		SetHealth(-3.0f);
	}
}

void APlayerChar::GiveResource(float amount, FString resourceType)
{
	//Adds to the 0 index if the resourceType is wood
	if (resourceType == "Wood")
	{
		ResourcesArray[0] = ResourcesArray[0] + amount;
	}
	//Adds to the 1 index if the resourceType is stone
	if (resourceType == "Stone")
	{
		ResourcesArray[1] = ResourcesArray[1] + amount;
	}
	//Adds to the 2 index if the resourceType is berry
	if (resourceType == "Berry")
	{
		ResourcesArray[2] = ResourcesArray[2] + amount;
	}
}

void APlayerChar::UpdateResources(float woodAmount, float stoneAmount, FString buildingObject)
{
	//Check to make sure that the player has enough wood to build the part
	if (woodAmount <= ResourcesArray[0])
	{
		//Check to make sure the player has enough stone to build the part
		if (stoneAmount <= ResourcesArray[1])
		{
			//Subtracts both woodAmount and stoneAmount from the respective indexes in ResourcesArray
			ResourcesArray[0] = ResourcesArray[0] - woodAmount;
			ResourcesArray[1] = ResourcesArray[1] - stoneAmount;
			//Check to see if the buildingObject is a wall
			if (buildingObject == "Wall")
			{
				//Adds 1 wall to the BuildingArray
				BuildingArray[0] = BuildingArray[0] + 1;
			}
			//Check to see if the buildingObject is a floor
			if (buildingObject == "Floor")
			{
				//Adds 1 floor to the BuildingArray
				BuildingArray[1] = BuildingArray[1] + 1;
			}
			//Check to see if the buildingObject is a ceiling
			if (buildingObject == "Ceiling")
			{
				//Adds 1 ceiling to the BuildingArray
				BuildingArray[2] = BuildingArray[2] + 1;
			}
		}
	}
}

void APlayerChar::SpawnBuilding(int32 buildingID, bool& isSuccess)
{
	//Check to see if the player is already building
	if (!isBuilding)
	{
		//Check to make sure the player has at least 1 of the requested building parts
		if (BuildingArray[buildingID] >= 1)
		{
			//Sets isBuilding to true, begins a trace, and spawns the requested part
			isBuilding = true;
			FActorSpawnParameters SpawnParams;
			FVector StartLocation = PlayerCamComp->GetComponentLocation();
			FVector Direction = PlayerCamComp->GetForwardVector() * 400.0f;
			FVector EndLocation = StartLocation + Direction;
			FRotator myRot(0, 0, 0);

			BuildingArray[buildingID] = BuildingArray[buildingID] - 1;

			spawnedPart = GetWorld()->SpawnActor<ABuildingPart>(BuildPartClass, EndLocation, myRot, SpawnParams);

			isSuccess = true;
		}
		else
		{
			isSuccess = false;
		}
		
	}
}

void APlayerChar::RotateBuilding()
{
	if (isBuilding)
	{
		//Rotates the part 90 degrees
		spawnedPart->AddActorWorldRotation(FRotator(0, 90, 0));
	}
}

