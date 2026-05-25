// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/TextRenderComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Resources_M.generated.h"

UCLASS()
class GAM312_STEELE_API AResources_M : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AResources_M();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	//Creates the variable resourceName and initializes it to wood
	UPROPERTY(EditAnywhere)
		FString resourceName = TEXT("Wood");
	//Creates the variable resourceAmount and initializes it to 5
	UPROPERTY(EditAnywhere)
		int32 resourceAmount = 5;
	//Creates the variable totalResource and initializes it to 100
	UPROPERTY(EditAnywhere)
		int32 totalResource = 100;
	//Creates the text variable tempText
	UPROPERTY()
		FText tempText;
	//Creates the text render component
	UPROPERTY(EditAnywhere)
		UTextRenderComponent* ResourceNameTxt;
	//Creates the static mesh component for the resource
	UPROPERTY(EditAnywhere)
		UStaticMeshComponent* Mesh;


};
