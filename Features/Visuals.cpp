#include "Features.hpp"
#include "Menu/ui.hpp"
#include "SDK/Color4.h"

void DrawBone(Player* player, HumanBoneType startBone, HumanBoneType endBone, Color4 color)
{
	Vector3 startPos = player->GetHumanBonePosition(startBone);

	if (startPos.Zero())
		return;

	Vector3 endPos = player->GetHumanBonePosition(endBone);

	if (endPos.Zero())
		return;

	CRender::line({ startPos.x, startPos.y }, { endPos.x, endPos.y }, color, false, 0.8f);
}

void DrawSkeleton(Player* player, Color4 color)
{
	DrawBone(player, HumanBoneType::HEAD, HumanBoneType::NECK, color);
	DrawBone(player, HumanBoneType::NECK, HumanBoneType::SPINE, color);
	DrawBone(player, HumanBoneType::SPINE, HumanBoneType::PELVIS, color);

	DrawBone(player, HumanBoneType::NECK, HumanBoneType::L_HAND0, color);
	DrawBone(player, HumanBoneType::NECK, HumanBoneType::R_HAND0, color);

	DrawBone(player, HumanBoneType::R_HAND0, HumanBoneType::R_HAND1, color);
	DrawBone(player, HumanBoneType::L_HAND0, HumanBoneType::L_HAND1, color);

	DrawBone(player, HumanBoneType::R_HAND1, HumanBoneType::R_HAND2, color);
	DrawBone(player, HumanBoneType::L_HAND1, HumanBoneType::L_HAND2, color);

	DrawBone(player, HumanBoneType::PELVIS, HumanBoneType::R_KNEE, color);
	DrawBone(player, HumanBoneType::PELVIS, HumanBoneType::L_KNEE, color);

	DrawBone(player, HumanBoneType::R_KNEE, HumanBoneType::R_FOOT, color);
	DrawBone(player, HumanBoneType::L_KNEE, HumanBoneType::L_FOOT, color);
}


void CFeatures::visuals(Player* player)
{
	auto FootPos3D = player->GetHumanBonePosition(HumanBoneType::ROOT);

	if (FootPos3D.Zero())
		return;

	auto FootPos = player->GetHumanBonePosition(HumanBoneType::ROOT);

	if (FootPos.Zero())
		return;

	auto HeadPos = player->GetHumanBonePosition(HumanBoneType::HEAD);

	if (HeadPos.Zero())
		return;

	auto BoxColor = plusminus::ui::get_color("box");

	if (plusminus::ui::get_bool("box"))
	{
		const float CornerHeight = abs(HeadPos.y - FootPos.y);
		const float CornerWidth = CornerHeight * 0.66f;
		switch (plusminus::ui::get_combobox("box type"))
		{
		case 0:
			CRender::rectangle({ HeadPos.x - (CornerWidth / 2), HeadPos.y }, { CornerWidth, CornerHeight }, { 0, 0, 0 }, 1.2f);
			CRender::rectangle({ HeadPos.x - (CornerWidth / 2), HeadPos.y }, { CornerWidth, CornerHeight }, BoxColor, 1.1f);
			break;
		case 1:
			const auto X = HeadPos.x - (CornerWidth / 2);
			const auto Y = HeadPos.y;
			const auto thickness = 1.5f;
			float lineW = (CornerWidth / 4);
			float lineH = (CornerHeight / 4);

			CRender::line({ X, Y }, { X, Y + lineH }, Color4(0, 0, 0), false, 3);
			CRender::line({ X, Y }, { X + lineW, Y }, Color4(0, 0, 0), false, 3);
			CRender::line({ X + CornerWidth - lineW, Y }, { X + CornerWidth, Y }, Color4(0, 0, 0), false, 3);
			CRender::line({ X + CornerWidth, Y }, { X + CornerWidth, Y + lineH }, Color4(0, 0, 0), false, 3);
			CRender::line({ X, Y + CornerHeight - lineH }, { X, Y + CornerHeight }, Color4(0, 0, 0), false, 3);
			CRender::line({ X, Y + CornerHeight }, { X + lineW, Y + CornerHeight }, Color4(0, 0, 0), false, 3);
			CRender::line({ X + CornerWidth - lineW, Y + CornerHeight }, { X + CornerWidth, Y + CornerHeight }, Color4(0, 0, 0), false, 3);
			CRender::line({ X + CornerWidth, Y + CornerHeight - lineH }, { X + CornerWidth, Y + CornerHeight }, Color4(0, 0, 0), false, 3);


			CRender::line({ X, Y }, { X, Y + lineH }, BoxColor, false, thickness);
			CRender::line({ X, Y }, { X + lineW, Y }, BoxColor, false, thickness);
			CRender::line({ X + CornerWidth - lineW, Y }, { X + CornerWidth, Y }, BoxColor, false, thickness);
			CRender::line({ X + CornerWidth, Y }, { X + CornerWidth, Y + lineH }, BoxColor, false, thickness);
			CRender::line({ X, Y + CornerHeight - lineH }, { X, Y + CornerHeight }, BoxColor, false, thickness);
			CRender::line({ X, Y + CornerHeight }, { X + lineW, Y + CornerHeight }, BoxColor, false, thickness);
			CRender::line({ X + CornerWidth - lineW, Y + CornerHeight }, { X + CornerWidth, Y + CornerHeight }, BoxColor, false, thickness);
			CRender::line({ X + CornerWidth, Y + CornerHeight - lineH }, { X + CornerWidth, Y + CornerHeight }, BoxColor, false, thickness);
			CRender::line({ X + CornerWidth, Y + CornerHeight - lineH }, { X + CornerWidth, Y + CornerHeight }, BoxColor, false, thickness);
			break;
		}
	}

	if (plusminus::ui::get_bool("name"))
	{
		const auto playerName = player->GetPlayerProfile()->get_name();
		CRender::text({ HeadPos.x, HeadPos.y - 10.f }, plusminus::ui::get_color("name"), 11.f, true, true, playerName);
	}

	if (plusminus::ui::get_bool("distance"))
	{
		const auto strDistance = std::to_wstring(static_cast<int>(player->GetDistance())).append(L"m");
		CRender::text({ HeadPos.x, FootPos.y + 18.f }, plusminus::ui::get_color("distance"), 10.f, true, true, strDistance);
	}

	if (plusminus::ui::get_bool("skeleton"))
	{
		DrawSkeleton(player, plusminus::ui::get_color("skeleton"));
	}

	if (plusminus::ui::get_bool("weapon"))
	{
		const auto weapon_str = player->GetProceduralWeaponAnimation()->GetWeaponName();
		CRender::text({HeadPos.x, FootPos.y + 5.f}, plusminus::ui::get_color("weapon"), 11.f, true, true, weapon_str);
	}
}
