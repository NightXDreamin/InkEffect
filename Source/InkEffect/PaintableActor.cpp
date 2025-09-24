// Fill out your copyright notice in the Description page of Project Settings.

#include "PaintableActor.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Kismet/KismetRenderingLibrary.h" // Required for clearing RT

// Sets default values
APaintableActor::APaintableActor()
{
    // Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
    PrimaryActorTick.bCanEverTick = false;

    // Create and setup the static mesh component
    PaintableMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PaintableMesh"));
    RootComponent = PaintableMesh;

    // Initialize variables
    DynamicMaterialInstance = nullptr;
}

// Called when an instance of this class is placed or loaded in the world, or when properties are changed.
void APaintableActor::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);
    
    // This allows us to see the base texture update live in the editor
    InitializeDynamicMaterial();
}

// Called when the game starts or when spawned
void APaintableActor::BeginPlay()
{
    Super::BeginPlay();

    // 1. Initialize the Dynamic Material again for runtime
    InitializeDynamicMaterial();

    // 2. Create and Clear the Render Target
    if (!InkRenderTarget)
    {
        // If no RT is assigned, create one dynamically
        InkRenderTarget = UKismetRenderingLibrary::CreateRenderTarget2D(this, RenderTargetSize, RenderTargetSize);
    }

    if (InkRenderTarget)
    {
        // Clear the Render Target to black (ensuring no leftover data)
        UKismetRenderingLibrary::ClearRenderTarget2D(this, InkRenderTarget, FLinearColor::Black);
        
        // 3. Set the created/cleared RT to the MID
        if (DynamicMaterialInstance)
        {
            // The parameter name "SplashRT" is specified by you
            DynamicMaterialInstance->SetTextureParameterValue(FName("SplashRT"), InkRenderTarget);
        }
    }
}

void APaintableActor::InitializeDynamicMaterial()
{
    // Check if we have a valid mesh and parent material to work with
    if (!PaintableMesh || !ParentMaterial)
    {
        return;
    }

    // Create a Dynamic Material Instance from the specified Parent Material
    // We get the material from slot 0. If it's already our MID, we don't create a new one.
    DynamicMaterialInstance = Cast<UMaterialInstanceDynamic>(PaintableMesh->GetMaterial(0));
    if (!DynamicMaterialInstance || DynamicMaterialInstance->Parent != ParentMaterial)
    {
        DynamicMaterialInstance = PaintableMesh->CreateAndSetMaterialInstanceDynamicFromMaterial(0, ParentMaterial);
    }
    
    // If the MID is successfully created, set its parameters
    if (DynamicMaterialInstance)
    {
        // Set the 'Albedo' texture parameter as requested
        if (BaseTexture)
        {
            DynamicMaterialInstance->SetTextureParameterValue(FName("Albedo"), BaseTexture);
        }
    }
}