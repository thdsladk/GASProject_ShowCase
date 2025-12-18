#pragma once


namespace Combat
{

}

namespace Ability
{

}

UENUM()
enum class EJWCollisionShapeType : uint8
{
	Line	UMETA(DisplayName = "Line"),
	Box		UMETA(DisplayName = "Box"),
	Sphere	UMETA(DisplayName = "Sphere"),
	Capsule	UMETA(DisplayName = "Capsule"),
	End
};

UENUM()
enum class ECombatMode : uint8
{
	IdleMode		UMETA(DisplayName = "IdleMode"),
	MeleeMode		UMETA(DisplayName = "MeleeMode"),
	RangeMode		UMETA(DisplayName = "RangeMode"),
	DualBladeMode	UMETA(DisplayName = "DualBladeMode"),
	End
};

UENUM()
enum class EEquipmentType : uint8
{
	None			UMETA(DisplayName = "None"),
	Sword			UMETA(DisplayName = "Sword"),
	Shield			UMETA(DisplayName = "Shield"),
	Bow				UMETA(DisplayName = "Bow"),
	DualBladeL		UMETA(DisplayName = "DualBladeL"),
	DualBladeR		UMETA(DisplayName = "DualBladeR"),
	End
};



// uint8 로 해야 데이터를 보낼때 문제가 안생긴다. 단 128라는 갯수 제한이 있다...
UENUM()
enum class EInputAbilityID : uint8
{
	Jump 					UMETA(DisplayName = "Jump"),
	Attack					UMETA(DisplayName = "Attack"),
	Skill					UMETA(DisplayName = "Skill"),
	Sprint					UMETA(DisplayName = "Sprint"),
	Dodge					UMETA(DisplayName = "Dodge"),
	ChangeCombatMode		UMETA(DisplayName = "ChangeCombatMode"),
	RangeAttack				UMETA(DisplayName = "RangeAttack"),
	Defense					UMETA(DisplayName = "Defense"),
	SkillQ					UMETA(DisplayName = "SkillQ"),
	SkillE					UMETA(DisplayName = "SkillE"),
	SkillR					UMETA(DisplayName = "SkillR"),
	End						UMETA(DisplayName = "End")
};

UENUM()
enum class EJWSuccessType : uint8
{
	Successful,
	Failed
};

UENUM()
enum class EJWConfirmType : uint8
{
	Yes,
	No
};

UENUM()
enum class EJWValidType : uint8
{
	Valid,
	Invalid
};


// 참고 사항
/*

네임 스페이스를 사용해서 정의하면 아래 문법으로 열거형의 이름값을 생략해서 사용할 수 있다. 

using ECombatMode;
using EEquipmentType;
using EJWSuccessType;
using EJWConfirmType;
using EJWValidType;



*/