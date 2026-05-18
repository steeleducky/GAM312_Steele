// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include <Camera/CameraComponent.h>
#include "Resources_M.h"
#include <Kismet/GameplayStatics.h>
#include "PlayerChar.generated.h"

UCLASS()
class GAM312_STEELE_API APlayerChar : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	APlayerChar();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	//Begins the function declarations for the movement functionality of the player.
	UFUNCTION()
		void MoveForward(float axisValue);

	UFUNCTION()
		void MoveRight(float axisValue);

	UFUNCTION()
		void StartJump();

	UFUNCTION()
		void StopJump();

	UFUNCTION()
		void FindObject();
//Declaration for the camera component that will be attached to the player
	UPROPERTY(VisibleAnywhere)
		UCameraComponent* PlayerCamComp;

	//Adds the Health variable, initializes it to 100, and adds the variable to the Player Stats category
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Player Stats")
		float Health = 100.0f;
	//Adds the Hunger variable, initializes it to 100, and adds the variable to the Player Stats category
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Player Stats")
		float Hunger = 100.0f;
	//Creates the Stamina variable, initializes it to 100, and adds the variable to the Player Stats category
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Player Stats")
		float Stamina = 100.0f;
	//Creates the int variable to track how much wood the player has
	UPROPERTY(EditAnywhere, Category = "Resources")
		int Wood;
	//Creates the stone variable to track how much stone the player has
	UPROPERTY(EditAnywhere, Category = "Resources")
		int Stone;
	//Creates the berry variable to track how many berries the player has
	UPROPERTY(EditAnywhere, Category = "Resources")
		int Berry;
	//Creates the int array to hold the number of each resource that the player has
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Resources")
		TArray<int> ResourcesArray;
	//Creates the string array to organize the different resource types.
	UPROPERTY(EditAnywhere, Category = "Resources")
		TArray<FString> ResourcesNameArray;
	//Creates the hit decal to show what the player is interacting with
	UPROPERTY (EditAnywhere, Category = "HitMarker")
		UMaterialInterface* hitDecal;
	//Declares the SetHealth function
	UFUNCTION(BlueprintCallable)
		void SetHealth(float amount);
	//Declares the SetHunger function
	UFUNCTION(BlueprintCallable)
		void SetHunger(float amount);
	//Declares the SetStamina function
	UFUNCTION(BlueprintCallable)
		void SetStamina(float amount);
	//Declares the DecreaseStats function
	UFUNCTION()
		void DecreaseStats();
	//Declares the GiveResource function
	UFUNCTION()
		void GiveResource(float amount, FString resourceType);


};
