#include "GP_Specialization/Public/SmartObjects/SmartObjectSubsystem.h"
#include "GP_Specialization/Public/SmartObjects/SmartObjectComponent.h"

void USmartObjectSubsystem::RegisterSmartObject(USmartObjectComponent* Component)
{
    if (!Component || !Component->GetObjectId().IsValid())
    {
        return;
    }

    RegisteredObjects.Add(Component->GetObjectId(), Component);
}

void USmartObjectSubsystem::UnregisterSmartObject(const FGuid& ObjectId)
{
    RegisteredObjects.Remove(ObjectId);

    // If an adventurer had claimed or was using this object, invalidate the claim immediately
    if (FGuid* TokenPtr = ObjectToClaimToken.Find(ObjectId))
    {
        const FGuid Token = *TokenPtr;
        FSmartObjectClaimHandle InvalidatedHandle;

        if (const FActiveClaim* Claim = ClaimsByToken.Find(Token))
        {
            InvalidatedHandle = Claim->Handle;
        }

        ObjectToClaimToken.Remove(ObjectId);
        ClaimsByToken.Remove(Token);

        if (InvalidatedHandle.IsValid())
        {
            BroadcastClaimEnded(InvalidatedHandle, ESmartObjectEndReason::Invalidated);
        }
    }
}

void USmartObjectSubsystem::NotifyInteractionEnded(const FGuid& ObjectId, ESmartObjectEndReason Reason)
{
    if (FGuid* TokenPtr = ObjectToClaimToken.Find(ObjectId))
    {
        const FGuid Token = *TokenPtr;
        FSmartObjectClaimHandle EndedHandle;

        if (const FActiveClaim* Claim = ClaimsByToken.Find(Token))
        {
            EndedHandle = Claim->Handle;
        }

        ObjectToClaimToken.Remove(ObjectId);
        ClaimsByToken.Remove(Token);

        if (EndedHandle.IsValid())
        {
            BroadcastClaimEnded(EndedHandle, Reason);
        }
    }
}

void USmartObjectSubsystem::GetAllAdvertisements(TArray<FSmartObjectAdvertisement>& OutAdvertisements) const
{
    OutAdvertisements.Reset(RegisteredObjects.Num());

    for (const TPair<FGuid, TWeakObjectPtr<USmartObjectComponent>>& Pair : RegisteredObjects)
    {
        if (const USmartObjectComponent* Comp = Pair.Value.Get())
        {
            const bool bIsClaimed = ObjectToClaimToken.Contains(Pair.Key);
            OutAdvertisements.Add(Comp->BuildAdvertisement(bIsClaimed));
        }
    }
}

bool USmartObjectSubsystem::TryClaimObject(const FGuid& ObjectId, AActor* Claimer, FSmartObjectClaimHandle& OutHandle)
{
    if (!Claimer || !RegisteredObjects.Contains(ObjectId) || ObjectToClaimToken.Contains(ObjectId))
    {
        return false;
    }

    if (!RegisteredObjects[ObjectId].IsValid())
    {
        return false;
    }

    FSmartObjectClaimHandle Handle;
    Handle.ClaimToken = FGuid::NewGuid();
    Handle.ObjectId = ObjectId;

    FActiveClaim Claim;
    Claim.Handle = Handle;
    Claim.Claimer = Claimer;

    ClaimsByToken.Add(Handle.ClaimToken, Claim);
    ObjectToClaimToken.Add(ObjectId, Handle.ClaimToken);

    OutHandle = Handle;
    return true;
}

bool USmartObjectSubsystem::StartInteraction(
    const FSmartObjectClaimHandle& Handle,
    TScriptInterface<ISmartObjectTargetInterface> Target)
{
    if (!Handle.IsValid() || !ClaimsByToken.Contains(Handle.ClaimToken))
    {
        return false;
    }

    TWeakObjectPtr<USmartObjectComponent>* CompPtr = RegisteredObjects.Find(Handle.ObjectId);
    USmartObjectComponent* Comp = CompPtr ? CompPtr->Get() : nullptr;
    if (!Comp)
    {
        return false;
    }

    return Comp->BeginInteraction(Target);
}

void USmartObjectSubsystem::ReleaseClaim(const FSmartObjectClaimHandle& Handle)
{
    if (!Handle.IsValid() || !ClaimsByToken.Contains(Handle.ClaimToken))
    {
        return;
    }

    if (TWeakObjectPtr<USmartObjectComponent>* CompPtr = RegisteredObjects.Find(Handle.ObjectId))
    {
        if (USmartObjectComponent* Comp = CompPtr->Get())
        {
            Comp->AbortInteractionSilently();
        }
    }

    ObjectToClaimToken.Remove(Handle.ObjectId);
    ClaimsByToken.Remove(Handle.ClaimToken);

    BroadcastClaimEnded(Handle, ESmartObjectEndReason::Cancelled);
}

FString USmartObjectSubsystem::FormatAdvertisement(const FSmartObjectAdvertisement& Ad)
{
    TArray<FString> DeltaStrings;
    DeltaStrings.Reserve(Ad.AdvertisedDeltas.Num());
    for (const FNeedEffectDelta& Delta : Ad.AdvertisedDeltas)
    {
        DeltaStrings.Add(FString::Printf(TEXT("%s %+.1f"), *Delta.TargetTag.ToString(), Delta.Magnitude));
    }

    const FString DeltasJoined = DeltaStrings.Num() > 0 ? FString::Join(DeltaStrings, TEXT(", ")) : TEXT("None");
    const FString ReqTags = Ad.RequiredTargetTags.IsEmpty() ? TEXT("None") : Ad.RequiredTargetTags.ToStringSimple();

    return FString::Printf(
        TEXT("[%s] Lv.%d | Dur: %.1fs | Claimed: %s | Deltas: (%s) | Req: (%s) | Loc: %s"),
        *Ad.DisplayName.ToString(),
        Ad.UpgradeLevel,
        Ad.DurationSeconds,
        Ad.bIsClaimed ? TEXT("Yes") : TEXT("No"),
        *DeltasJoined,
        *ReqTags,
        *Ad.InteractionLocation.ToCompactString()
    );
}

bool USmartObjectSubsystem::TryUpgradeObject(const FGuid& ObjectId)
{
    TWeakObjectPtr<USmartObjectComponent>* CompPtr = RegisteredObjects.Find(ObjectId);
    USmartObjectComponent* Comp = CompPtr ? CompPtr->Get() : nullptr;
    if (!Comp)
    {
        return false;
    }

    return Comp->Upgrade();
}

void USmartObjectSubsystem::BroadcastClaimEnded(const FSmartObjectClaimHandle& Handle, ESmartObjectEndReason Reason)
{
    ClaimEndedDelegate.Broadcast(Handle, Reason);
    OnClaimEndedBP.Broadcast(Handle, Reason);
}
