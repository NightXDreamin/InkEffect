// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PaintableActor.generated.h"

// Forward declarations
class UStaticMeshComponent;
class UTexture;
class UTextureRenderTarget2D;
class UMaterialInstanceDynamic;
class UMaterialInterface;

UCLASS(Blueprintable, BlueprintType)
class INKEFFECT_API APaintableActor : public AActor
{
    GENERATED_BODY()

public:
    // Sets default values for this actor's properties
    APaintableActor();

    // Called when the actor is constructed or a property is changed in the editor
    virtual void OnConstruction(const FTransform& Transform) override;

protected:
    // Called when the game starts or when spawned
    virtual void BeginPlay() override;

    // Helper function to setup the Dynamic Material Instance (MID)
    void InitializeDynamicMaterial();

    // The main static mesh component for this paintable object.
    // The mesh itself can be set directly on this component in the editor.
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    UStaticMeshComponent* PaintableMesh;

    // The Parent Material that will be instanced. This should be your M_PaintableItem.
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Paintable | Setup")
    UMaterialInterface* ParentMaterial;

    // The base texture to be applied to the 'Albedo' parameter in the MID.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Paintable | Setup", meta = (DisplayName = "Base Albedo Texture"))
    UTexture* BaseTexture;

    // The Render Target to draw paint splashes on. Can be left empty to auto-generate.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Paintable | Setup", meta = (DisplayName = "Splash Render Target"))
    UTextureRenderTarget2D* InkRenderTarget;

    // The resolution for the auto-generated Render Target if the above is not set.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Paintable | Setup", meta = (ClampMin = "256", ClampMax = "4096"))
    int32 RenderTargetSize = 1024;

private:
    // Pointer to our dynamically created material instance
    UPROPERTY()
    UMaterialInstanceDynamic* DynamicMaterialInstance;
};