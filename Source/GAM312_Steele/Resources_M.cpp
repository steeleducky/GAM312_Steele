// Fill out your copyright notice in the Description page of Project Settings.


#include "Resources_M.h"

// Sets default values
AResources_M::AResources_M()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	//Adds the text render to the resource
	ResourceNameTxt = CreateDefaultSubobject<UTextRenderComponent>(TEXT("Text Render"));
	//Adds the Mesh component
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	//Makes the root component the mesh
	RootComponent = Mesh;
	//Attaches the resourceNameTxt to the Mesh
	ResourceNameTxt->SetupAttachment(Mesh);

}

// Called when the game starts or when spawned
void AResources_M::BeginPlay()
{
	Super::BeginPlay();

	//At the start of the game tempText is set to the resourceName
	tempText = tempText.FromString(resourceName);
	//ResourceNameTxt is then set to tempText
	ResourceNameTxt->SetText(tempText);
	
}

// Called every frame
void AResources_M::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

