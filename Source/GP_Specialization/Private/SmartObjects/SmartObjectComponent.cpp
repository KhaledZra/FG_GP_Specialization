#include "GP_Specialization/Public/SmartObjects/SmartObjectComponent.h"
#include "GP_Specialization/Public/SmartObjects/SmartObjectDefinition.h"
#include "GP_Specialization/Public/SmartObjects/SmartObjectSubsystem.h"
#include "Engine/World.h"

USmartObjectComponent::USmartObjectComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
    PrimaryComponentTick.bStartWithTickEnabled = false;
}

void USmartObjectComponent::BeginPlay()
{
    Super::BeginPlay();

    ObjectId = FGuid::NewGuid();

    if (UWorld* World = GetWorld())
    {
        if (USmartObjectSubsystem* Subsystem = World->GetSubsystem<USmartObjectSubsystem>())
        {
            Subsystem->RegisterSmartObject(this);
        }
    }
}

void USmartObjectComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    AbortInteractionSilently();

    if (UWorld* World = GetWorld())
    {
        if (USmartObjectSubsystem* Subsystem = World->GetSubsystem<USmartObjectSubsystem>())
        {
            Subsystem->UnregisterSmartObject(ObjectId);
        }
    }

    Super::EndPlay(EndPlayReason);
}

bool USmartObjectComponent::CanUpgrade() const
{
    return Definition && UpgradeLevel < Definition->GetMaxUpgradeLevel();
}

bool USmartObjectComponent::Upgrade()
{
    if (!CanUpgrade())
    {
        return false;
    }

    ++UpgradeLevel;
    OnUpgraded.Broadcast(UpgradeLevel);
    return true;
}

float USmartObjectComponent::GetInteractionProgress() const
{
    if (!bIsInteracting || InteractionDuration <= KINDA_SMALL_NUMBER)
    {
        return 0.f;
    }
    return FMath::Clamp(InteractionElapsed / InteractionDuration, 0.f, 1.f);
}

FSmartObjectAdvertisement USmartObjectComponent::BuildAdvertisement(bool bIsClaimed) const
{
    FSmartObjectAdvertisement Ad;
    Ad.ObjectId = ObjectId;
    Ad.InteractionLocation = GetComponentLocation();
    Ad.UpgradeLevel = UpgradeLevel;
    Ad.bIsClaimed = bIsClaimed;

    if (Definition)
    {
        Ad.DisplayName = Definition->DisplayName;
        Ad.DurationSeconds = Definition->GetEffectiveDuration(UpgradeLevel);
        Ad.RequiredTargetTags = Definition->RequiredTargetTags;
        Ad.bCanUpgrade = CanUpgrade();
        Ad.NextUpgradeCostGold = Definition->GetNextUpgradeCost(UpgradeLevel);
        Definition->AppendBaseAdvertisedDeltas(Ad.AdvertisedDeltas, UpgradeLevel);
    }

    return Ad;
}

bool USmartObjectComponent::BeginInteraction(const TScriptInterface<ISmartObjectTargetInterface>& Target)
{
    UObject* TargetObj = Target.GetObject();
    if (bIsInteracting || !Definition || !TargetObj || !TargetObj->Implements<USmartObjectTargetInterface>())
    {
        return false;
    }

    ActiveTarget = TargetObj;
    InteractionElapsed = 0.f;
    InteractionDuration = Definition->GetEffectiveDuration(UpgradeLevel);
    bIsInteracting = true;
    SetComponentTickEnabled(true);
    
    OnInteractionStarted.Broadcast();
    return true;
}

void USmartObjectComponent::AbortInteractionSilently()
{
    const bool bWasInteracting = bIsInteracting;
    
    bIsInteracting = false;
    InteractionElapsed = 0.f;
    ActiveTarget.Reset();
    SetComponentTickEnabled(false);
    
    if (bWasInteracting)
    {
        OnInteractionEnded.Broadcast();
    }
}

void USmartObjectComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

    if (!bIsInteracting)
    {
        return;
    }

    if (!ActiveTarget.IsValid())
    {
        AbortInteractionSilently();
        if (UWorld* World = GetWorld())
        {
            if (USmartObjectSubsystem* Subsystem = World->GetSubsystem<USmartObjectSubsystem>())
            {
                Subsystem->NotifyInteractionEnded(ObjectId, ESmartObjectEndReason::Cancelled);
            }
        }
        return;
    }

    InteractionElapsed += DeltaTime;
    if (InteractionElapsed >= InteractionDuration)
    {
        CompleteInteraction();
    }
}

void USmartObjectComponent::CompleteInteraction()
{
    // Store object and then abort interaction to reset state before applying effects
    UObject* TargetObj = ActiveTarget.Get();
    AbortInteractionSilently();

    if (TargetObj && TargetObj->Implements<USmartObjectTargetInterface>())
    {
        ApplyEffects(TargetObj);
    }

    if (UWorld* World = GetWorld())
    {
        if (USmartObjectSubsystem* Subsystem = World->GetSubsystem<USmartObjectSubsystem>())
        {
            Subsystem->NotifyInteractionEnded(ObjectId, ESmartObjectEndReason::Completed);
        }
    }
}

void USmartObjectComponent::ApplyEffects(UObject* TargetObject) const
{
if (!Definition || !TargetObject)
    {
        return;
    }

    const float Mult = Definition->GetEffectMultiplier(UpgradeLevel);
    for (const TInstancedStruct<FSmartObjectEffectBase>& Struct : Definition->Effects)
    {
        if (const FSmartObjectEffectBase* Effect = Struct.GetPtr())
        {
            Effect->Apply(TargetObject, Mult);
        }
    }
}