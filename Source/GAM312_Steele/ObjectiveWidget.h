// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ObjectiveWidget.generated.h"

/**
 * 
 */
UCLASS()
class GAM312_STEELE_API UObjectiveWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	//Creates the UpdatematObj function to be able to track the number of materials collected by the player
	UFUNCTION(BlueprintImplementableEvent)
		void UpdatematObj(float matsCollected);
	//Creates the UpdatebuildObj function to track the number of objects the player builds.
	UFUNCTION(BlueprintImplementableEvent)
		void UpdatebuildObj(float objectsBuilt);
	
};
