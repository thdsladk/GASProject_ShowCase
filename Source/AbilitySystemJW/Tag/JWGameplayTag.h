#pragma once 

#include "GameplayTagContainer.h"


#define JWTAG_ACTOR_ROTATE FGameplayTag::RequestGameplayTag(FName("Actor.Action.Rotate"))
#define JWTAG_ACTOR_ISROTATING FGameplayTag::RequestGameplayTag(FName("Actor.State.IsRotating"))

#define JWTAG_DATA_DAMAGE FGameplayTag::RequestGameplayTag(FName("Data.Damage"))

// ##Begin Character State Tags
#define JWTAG_CHARACTER_ISDEAD FGameplayTag::RequestGameplayTag(FName("Character.State.IsDead"))
#define JWTAG_CHARACTER_INVINSIBLE FGameplayTag::RequestGameplayTag(FName("Character.State.Invinsible"))
#define JWTAG_CHARACTER_ISMOVE FGameplayTag::RequestGameplayTag(FName("Character.State.IsMove"))
#define JWTAG_CHARACTER_ISSTUN FGameplayTag::RequestGameplayTag(FName("Character.State.IsStun"))
#define JWTAG_CHARACTER_ALLOWPARRY FGameplayTag::RequestGameplayTag(FName("Character.State.AllowParry"))
// ##End Character State Tags



#define JWTAG_NPC_ISSTRAFING FGameplayTag::RequestGameplayTag(FName("NPC.Status.IsStrafing"))
#define JWTAG_NPC_ISUNDERATTACK FGameplayTag::RequestGameplayTag(FName("NPC.Status.IsUnderAttack"))


#define JWTAG_GAMEPLAYCUE_CHARACTER_ATTACKHIT FGameplayTag::RequestGameplayTag(FName("GameplayCue.Character.AttackHit"))

#define JWTAG_EVENT_CHARACTER_WEAPONEQUIP FGameplayTag::RequestGameplayTag(FName("Event.Character.Weapon.Equip"))
#define JWTAG_EVENT_CHARACTER_WEAPONUNEQUIP FGameplayTag::RequestGameplayTag(FName("Event.Character.Weapon.Unequip"))
#define JWTAG_EVENT_CHARACTER_HITPAUSE FGameplayTag::RequestGameplayTag(FName("Event.Character.HitPause"))
#define JWTAG_EVENT_CHARACTER_HITCHECK FGameplayTag::RequestGameplayTag(FName("Event.Character.Action.HitCheck"))
#define JWTAG_EVENT_CHARACTER_STUN FGameplayTag::RequestGameplayTag(FName("Event.Character.Action.Stun"))
#define JWTAG_EVENT_CHARACTER_LIGTHHIT FGameplayTag::RequestGameplayTag(FName("Event.Character.Action.LightHit"))
#define JWTAG_EVENT_CHARACTER_HEAVYHIT FGameplayTag::RequestGameplayTag(FName("Event.Character.Action.HeavyHit"))
#define JWTAG_EVENT_CHARACTER_FLOAT FGameplayTag::RequestGameplayTag(FName("Event.Character.Action.Float"))


#define JWTAG_CHARACTER_NATIVEHEAL FGameplayTag::RequestGameplayTag(FName("Character.Action.NativeHeal"))

#define JWTAG_PLAYER_IDLE FGameplayTag::RequestGameplayTag(FName("Player.CombatMode.Idle"))
#define JWTAG_PLAYER_MELEE FGameplayTag::RequestGameplayTag(FName("Player.CombatMode.Melee"))
#define JWTAG_PLAYER_RANGE FGameplayTag::RequestGameplayTag(FName("Player.CombatMode.Range"))
#define JWTAG_PLAYER_DUALBLADE FGameplayTag::RequestGameplayTag(FName("Player.CombatMode.DualBlade"))


#define JWTAG_PLAYER_WEAPON_SWORD FGameplayTag::RequestGameplayTag(FName("Player.Weapon.Sword"))
#define JWTAG_PLAYER_WEAPON_SHIELD FGameplayTag::RequestGameplayTag(FName("Player.Weapon.Shield"))
#define JWTAG_PLAYER_WEAPON_BOW FGameplayTag::RequestGameplayTag(FName("Player.Weapon.Bow"))
#define JWTAG_PLAYER_WEAPON_DUALBLADE FGameplayTag::RequestGameplayTag(FName("Player.Weapon.DualBlade"))


#define JWTAG_EVENT_WEAPON_SWORD FGameplayTag::RequestGameplayTag(FName("Event.Weapon.Sword"))
#define JWTAG_EVENT_WEAPON_SHIELD FGameplayTag::RequestGameplayTag(FName("Event.Weapon.Shield"))
#define JWTAG_EVENT_WEAPON_BOW FGameplayTag::RequestGameplayTag(FName("Event.Weapon.Bow"))
#define JWTAG_EVENT_WEAPON_DUALBLADE FGameplayTag::RequestGameplayTag(FName("Event.Weapon.DualBlade"))


#define JWTAG_SHARED_EVENT_MELEEDAMAGE FGameplayTag::RequestGameplayTag(FName("Shared.Event.MeleeDamage"))
#define JWTAG_SHARED_EVENT_RANGEDAMAGE FGameplayTag::RequestGameplayTag(FName("Shared.Event.RangeDamage"))
#define JWTAG_SHARED_EVENT_HITREACT FGameplayTag::RequestGameplayTag(FName("Shared.Event.HitReact"))

#define JWTAG_SHARED_SETBYCALLER_BASEDAMAGE FGameplayTag::RequestGameplayTag(FName("Shared.SetByCaller.BaseDamage"))
#define JWTAG_SHARED_ABILITY_HITREACT FGameplayTag::RequestGameplayTag(FName("Shared.Ability.HitReact"))





