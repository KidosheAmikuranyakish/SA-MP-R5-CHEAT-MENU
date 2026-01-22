#pragma once
#include "imgui/imgui.h"
#include "imgui/imgui_internal.h"
#include <map>

inline void ToggleButton(const char* str_id, bool* v)
{
	ImVec2 p = ImGui::GetCursorScreenPos();
	ImDrawList* draw_list = ImGui::GetWindowDrawList();

	float height = ImGui::GetFrameHeight();
	float width = height * 1.55f;
	float radius = height * 0.50f;

	ImGui::InvisibleButton(str_id, ImVec2(width, height));
	if (ImGui::IsItemClicked())
		*v = !*v;

	float t = *v ? 1.0f : 0.0f;

	ImGuiContext& g = *GImGui;
	float ANIM_SPEED = 0.08f;
	if (g.LastActiveId == g.CurrentWindow->GetID(str_id))// && g.LastActiveIdTimer < ANIM_SPEED)
	{
		float t_anim = ImSaturate(g.LastActiveIdTimer / ANIM_SPEED);
		t = *v ? (t_anim) : (1.0f - t_anim);
	}

	ImU32 col_bg;
	if (ImGui::IsItemHovered())
		col_bg = ImGui::GetColorU32(ImLerp(ImVec4(0.78f, 0.78f, 0.78f, 1.0f), ImVec4(0.64f, 0.83f, 0.34f, 1.0f), t));
	else
		col_bg = ImGui::GetColorU32(ImLerp(ImVec4(0.85f, 0.85f, 0.85f, 1.0f), ImVec4(0.56f, 0.83f, 0.26f, 1.0f), t));

	draw_list->AddRectFilled(p, ImVec2(p.x + width, p.y + height), col_bg, height * 0.5f);
	draw_list->AddCircleFilled(ImVec2(p.x + radius + t * (width - radius * 2.0f), p.y + radius), radius - 1.5f, IM_COL32(255, 255, 255, 255));
}

inline void HealthBar(float value, ImU32 color, const char* label = nullptr,
	float width = 220.f, float height = 18.f, bool showText = true)
{

	float normalized = 0.0f;

	if (value <= 100.f && value >= 0.f) {
		normalized = value / 100.f;
	}
	else if (value > 100.f) {
		normalized = 1.0f;
	}

	auto drawList = ImGui::GetWindowDrawList();
	auto position = ImGui::GetCursorScreenPos();


	ImVec2 size(width - 10.f, height);

	ImVec2 bgEnd(position.x + size.x, position.y + size.y);
	drawList->AddRectFilled(position, bgEnd, IM_COL32(20, 20, 20, 255));

	drawList->AddRect(position, bgEnd, IM_COL32(60, 60, 60, 255), 4.f, 0, 1.5f);

	float filledWidth = size.x * normalized;
	if (filledWidth > 0) {
		ImVec2 fillEnd(position.x + filledWidth, position.y + size.y);

		ImU32 darkColor = ImColor(
			ImColor(color).Value.x * 0.7f,
			ImColor(color).Value.y * 0.7f,
			ImColor(color).Value.z * 0.7f,
			ImColor(color).Value.w
		);

		drawList->AddRectFilledMultiColor(
			position, fillEnd,
			color, color,
			darkColor, darkColor
		);

		ImVec2 highlightStart(position.x, position.y);
		ImVec2 highlightEnd(position.x + filledWidth, position.y + size.y * 0.3f);
		drawList->AddRectFilled(highlightStart, highlightEnd,
			IM_COL32(255, 255, 255, 30), 4.f);
	}

	if (showText) {
		char text[16];
		snprintf(text, sizeof(text), "%.0f/100", value);

		ImVec2 textSize = ImGui::CalcTextSize(text);
		ImVec2 textPos(
			position.x + (size.x - textSize.x) * 0.5f,
			position.y + (size.y - textSize.y) * 0.5f
		);

		ImGui::SetWindowFontScale(0.6f);
		drawList->AddText(ImVec2(textPos.x + 1, textPos.y + 1),
			IM_COL32(0, 0, 0, 200), text);
		ImGui::SetWindowFontScale(0.6f);
		drawList->AddText(textPos, IM_COL32(255, 255, 255, 255), text);
	}

	if (label) {
		ImVec2 labelPos(position.x, position.y - ImGui::GetTextLineHeight() - 2);
		drawList->AddText(labelPos, IM_COL32(255, 255, 255, 220), label);
	}

	ImGui::Dummy(size);
}


namespace MaterialColors {
	constexpr ImU32 Red = IM_COL32(244, 67, 54, 255);
	constexpr ImU32 Pink = IM_COL32(233, 30, 99, 255);
	constexpr ImU32 Purple = IM_COL32(156, 39, 176, 255);
	constexpr ImU32 DeepPurple = IM_COL32(103, 58, 183, 255);
	constexpr ImU32 Blue = IM_COL32(33, 150, 243, 255);
	constexpr ImU32 LightBlue = IM_COL32(3, 169, 244, 255);
	constexpr ImU32 Cyan = IM_COL32(0, 188, 212, 255);
	constexpr ImU32 Teal = IM_COL32(0, 150, 136, 255);
	constexpr ImU32 Green = IM_COL32(76, 175, 80, 255);
	constexpr ImU32 LightGreen = IM_COL32(139, 195, 74, 255);
	constexpr ImU32 Lime = IM_COL32(205, 220, 57, 255);
	constexpr ImU32 Yellow = IM_COL32(255, 235, 59, 255);
	constexpr ImU32 Amber = IM_COL32(255, 193, 7, 255);
	constexpr ImU32 Orange = IM_COL32(255, 152, 0, 255);
	constexpr ImU32 DeepOrange = IM_COL32(255, 87, 34, 255);
	constexpr ImU32 Brown = IM_COL32(121, 85, 72, 255);
	constexpr ImU32 Grey = IM_COL32(158, 158, 158, 255);
	constexpr ImU32 BlueGrey = IM_COL32(96, 125, 139, 255);

	constexpr ImU32 DarkText = IM_COL32(33, 33, 33, 255);
	constexpr ImU32 LightText = IM_COL32(255, 255, 255, 255);
	constexpr ImU32 Background = IM_COL32(250, 250, 250, 255);
	constexpr ImU32 Card = IM_COL32(255, 255, 255, 255);
	constexpr ImU32 Shadow = IM_COL32(0, 0, 0, 25);
}

inline ImVec4 DarkenColor(const ImVec4& color, float amount) {
	return ImVec4(
		ImMax(0.0f, color.x - amount),
		ImMax(0.0f, color.y - amount),
		ImMax(0.0f, color.z - amount),
		color.w
	);
}

inline ImVec4 LightenColor(const ImVec4& color, float amount) {
	return ImVec4(
		ImMin(1.0f, color.x + amount),
		ImMin(1.0f, color.y + amount),
		ImMin(1.0f, color.z + amount),
		color.w
	);
}

inline void AddMaterialShadow(ImDrawList* drawList, const ImVec2& min, const ImVec2& max,
	ImU32 shadowColor = MaterialColors::Shadow, float elevation = 2.0f) {
	ImVec2 shadowMin = ImVec2(min.x + elevation, min.y + elevation);
	ImVec2 shadowMax = ImVec2(max.x + elevation, max.y + elevation);
	drawList->AddRectFilled(shadowMin, shadowMax, shadowColor, 4.0f);
}

inline bool MaterialCard(const char* label, const ImVec2& size = ImVec2(0, 0)) {
	ImGui::PushStyleColor(ImGuiCol_ChildBg, MaterialColors::Card);
	ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 4.0f);
	ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(16.0f, 16.0f));

	auto drawList = ImGui::GetWindowDrawList();
	ImVec2 min = ImGui::GetCursorScreenPos();

	bool open = ImGui::BeginChild(label, size, true);
	if (open) {
		ImVec2 max = ImVec2(min.x + ImGui::GetWindowWidth(), min.y + ImGui::GetWindowHeight());
		AddMaterialShadow(drawList, min, max);
	}

	ImGui::EndChild();
	ImGui::PopStyleVar(2);
	ImGui::PopStyleColor();

	return open;
}

inline bool MaterialButton(const char* label, ImU32 color = MaterialColors::Blue,
	const ImVec2& size = ImVec2(0, 0)) {
	ImVec4 colorVec = ImColor(color);

	float brightness = (colorVec.x + colorVec.y + colorVec.z) / 3.0f;

	ImVec4 hoverColor = (brightness > 0.5f) ?
		DarkenColor(colorVec, 0.1f) : LightenColor(colorVec, 0.1f);

	ImVec4 activeColor = (brightness > 0.5f) ?
		DarkenColor(colorVec, 0.2f) : LightenColor(colorVec, 0.2f);

	ImGui::PushStyleColor(ImGuiCol_Button, color);
	ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImGui::GetColorU32(hoverColor));
	ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImGui::GetColorU32(activeColor));
	ImGui::PushStyleColor(ImGuiCol_Text, MaterialColors::LightText);
	ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 4.0f);
	ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(16.0f, 8.0f));

	bool clicked = ImGui::Button(label, size);

	ImGui::PopStyleVar(2);
	ImGui::PopStyleColor(4);

	return clicked;
}

inline void MaterialProgressBar(float value, const char* label = nullptr,
	ImU32 color = MaterialColors::Blue,
	const ImVec2& size = ImVec2(200.0f, 8.0f)) {
	float normalized = ImClamp(value / 100.0f, 0.0f, 1.0f);
	auto drawList = ImGui::GetWindowDrawList();
	auto pos = ImGui::GetCursorScreenPos();

	AddMaterialShadow(drawList, pos, ImVec2(pos.x + size.x, pos.y + size.y));

	drawList->AddRectFilled(pos, ImVec2(pos.x + size.x, pos.y + size.y),
		IM_COL32(224, 224, 224, 255), 4.0f);

	if (normalized > 0.0f) {
		drawList->AddRectFilled(pos, ImVec2(pos.x + size.x * normalized, pos.y + size.y),
			color, 4.0f);
	}

	if (label) {
		ImGui::SetCursorScreenPos(ImVec2(pos.x, pos.y - ImGui::GetTextLineHeight() - 4.0f));
		ImGui::Text("%s", label);
		ImGui::SetCursorScreenPos(ImVec2(pos.x, pos.y + size.y + 4.0f));
	}
	else {
		ImGui::Dummy(ImVec2(0.0f, size.y));
	}
}

inline bool MaterialSliderFloat(const char* label, float* v, float v_min, float v_max,
	ImU32 color = MaterialColors::Blue, const char* format = "%.1f") {

	ImVec4 colorVec = ImColor(color);
	ImVec4 activeColor = DarkenColor(colorVec, 0.1f);

	ImGui::PushStyleColor(ImGuiCol_FrameBg, IM_COL32(224, 224, 224, 255));
	ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, IM_COL32(200, 200, 200, 255));
	ImGui::PushStyleColor(ImGuiCol_FrameBgActive, IM_COL32(180, 180, 180, 255));
	ImGui::PushStyleColor(ImGuiCol_SliderGrab, color);
	ImGui::PushStyleColor(ImGuiCol_SliderGrabActive, ImGui::GetColorU32(activeColor));
	ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 4.0f);

	bool changed = ImGui::SliderFloat(label, v, v_min, v_max, format);

	ImGui::PopStyleVar();
	ImGui::PopStyleColor(5);

	return changed;
}

inline bool MaterialToggle(const char* label, bool* v, ImU32 color = MaterialColors::Blue) {
	ImGui::PushID(label);

	ImVec2 pos = ImGui::GetCursorScreenPos();
	float height = ImGui::GetFrameHeight();
	float width = height * 1.8f;
	float radius = height * 0.5f;

	ImGui::InvisibleButton("toggle", ImVec2(width, height));
	if (ImGui::IsItemClicked()) *v = !*v;

	auto drawList = ImGui::GetWindowDrawList();
	float t = *v ? 1.0f : 0.0f;

	ImGuiContext& g = *GImGui;
	float ANIM_SPEED = 0.08f;
	if (ImGui::IsItemActive()) {
		t += g.IO.DeltaTime * ANIM_SPEED * (*v ? -1.0f : 1.0f);
		t = ImClamp(t, 0.0f, 1.0f);
	}

	ImU32 bgColor = ImGui::GetColorU32(ImLerp(
		ImVec4(0.78f, 0.78f, 0.78f, 1.0f),
		ImVec4(ImColor(color).Value.x, ImColor(color).Value.y, ImColor(color).Value.z, 0.5f),
		t));
	drawList->AddRectFilled(pos, ImVec2(pos.x + width, pos.y + height), bgColor, height * 0.5f);

	float circlePosX = ImLerp(pos.x + radius, pos.x + width - radius, t);
	drawList->AddCircleFilled(ImVec2(circlePosX, pos.y + radius), radius - 1.5f,
		IM_COL32(255, 255, 255, 255));

	ImGui::SameLine();
	ImGui::Text("%s", label);

	ImGui::PopID();
	return *v;
}

inline void MaterialSeparatorText(const char* text) {
	ImGui::PushStyleColor(ImGuiCol_Text, MaterialColors::Grey);
	ImGui::PushStyleVar(ImGuiStyleVar_SeparatorTextPadding, ImVec2(0.0f, 8.0f));

	ImGui::SeparatorText(text);

	ImGui::PopStyleVar();
	ImGui::PopStyleColor();
}

namespace ChineseColors {
	constexpr ImU32 WeChatGreen = IM_COL32(7, 193, 96, 255);    
	constexpr ImU32 AlipayBlue = IM_COL32(0, 122, 255, 255);    
	constexpr ImU32 TencentRed = IM_COL32(237, 73, 71, 255);    
	constexpr ImU32 Gold = IM_COL32(255, 197, 0, 255);          
	constexpr ImU32 DarkRed = IM_COL32(166, 29, 38, 255);       
	constexpr ImU32 Jade = IM_COL32(0, 168, 107, 255);          

	constexpr ImU32 LightBg = IM_COL32(245, 245, 249, 255);     
	constexpr ImU32 CardBg = IM_COL32(255, 255, 255, 255);      
	constexpr ImU32 Border = IM_COL32(230, 230, 230, 255);      
	constexpr ImU32 TextDark = IM_COL32(38, 38, 38, 255);       
	constexpr ImU32 TextLight = IM_COL32(153, 153, 153, 255);   
}

inline void AddChineseShadow(ImDrawList* drawList, const ImVec2& min, const ImVec2& max,
	ImU32 shadowColor = IM_COL32(0, 0, 0, 15), float radius = 8.0f) {
	ImVec2 shadowMin = ImVec2(min.x + 2.0f, min.y + 3.0f);
	ImVec2 shadowMax = ImVec2(max.x + 2.0f, max.y + 3.0f);
	drawList->AddRectFilled(shadowMin, shadowMax, shadowColor, radius);
}


inline bool ChineseCard(const char* label, const ImVec2& size = ImVec2(0, 0), bool withShadow = true) {
	ImGui::PushStyleColor(ImGuiCol_ChildBg, ChineseColors::CardBg);
	ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 12.0f);
	ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(20.0f, 16.0f));

	auto drawList = ImGui::GetWindowDrawList();
	ImVec2 min = ImGui::GetCursorScreenPos();

	bool open = ImGui::BeginChild(label, size, true);
	if (open && withShadow) {
		ImVec2 max = ImVec2(min.x + ImGui::GetWindowWidth(), min.y + ImGui::GetWindowHeight());
		AddChineseShadow(drawList, min, max);
	}

	ImGui::EndChild();
	ImGui::PopStyleVar(2);
	ImGui::PopStyleColor();

	return open;
}


inline bool ChineseButton(const char* label, ImU32 color = ChineseColors::WeChatGreen,
	const ImVec2& size = ImVec2(0, 0), const char* icon = nullptr) {
	ImVec4 colorVec = ImColor(color);
	ImVec4 hoverColor = ImVec4(
		ImMin(1.0f, colorVec.x + 0.1f),
		ImMin(1.0f, colorVec.y + 0.1f),
		ImMin(1.0f, colorVec.z + 0.1f),
		colorVec.w
	);

	ImVec4 activeColor = ImVec4(
		ImMax(0.0f, colorVec.x - 0.1f),
		ImMax(0.0f, colorVec.y - 0.1f),
		ImMax(0.0f, colorVec.z - 0.1f),
		colorVec.w
	);


	ImU32 topColor = ImGui::GetColorU32(colorVec);
	ImU32 bottomColor = ImGui::GetColorU32(DarkenColor(colorVec, 0.15f));

	ImGui::PushStyleColor(ImGuiCol_Button, topColor);
	ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImGui::GetColorU32(hoverColor));
	ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImGui::GetColorU32(activeColor));
	ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(255, 255, 255, 255));
	ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 25.0f);
	ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(20.0f, 12.0f));

	bool clicked = ImGui::Button(label, size);


	if (icon && clicked) {
		ImGui::SameLine();
		ImGui::Text(icon);
	}

	ImGui::PopStyleVar(2);
	ImGui::PopStyleColor(4);

	return clicked;
}


inline bool ChineseCheckbox(const char* label, bool* v, ImU32 color = ChineseColors::WeChatGreen) {
	ImGui::PushID(label);

	ImVec2 pos = ImGui::GetCursorScreenPos();
	float height = ImGui::GetFrameHeight();
	float width = height * 1.8f;

	ImGui::InvisibleButton("chinese_checkbox", ImVec2(width, height));
	if (ImGui::IsItemClicked()) *v = !*v;

	auto drawList = ImGui::GetWindowDrawList();
	float t = *v ? 1.0f : 0.0f;

	ImGuiContext& g = *GImGui;
	if (ImGui::IsItemActive()) {
		t += g.IO.DeltaTime * 0.1f * (*v ? 1.0f : -1.0f);
		t = ImClamp(t, 0.0f, 1.0f);
	}

	ImU32 bgColor = ImGui::GetColorU32(ImLerp(
		ImVec4(0.8f, 0.8f, 0.8f, 1.0f),
		ImVec4(ImColor(color).Value.x, ImColor(color).Value.y, ImColor(color).Value.z, 1.0f),
		t
	));

	drawList->AddRectFilled(pos, ImVec2(pos.x + width, pos.y + height), bgColor, height * 0.5f);

	float circlePosX = ImLerp(pos.x + height * 0.5f, pos.x + width - height * 0.5f, t);
	drawList->AddCircleFilled(ImVec2(circlePosX, pos.y + height * 0.5f), height * 0.4f,
		IM_COL32(255, 255, 255, 255));

	ImGui::SameLine();
	ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 8.0f);
	ImGui::Text("%s", label);

	ImGui::PopID();
	return *v;
}

inline bool ChineseSliderFloat(const char* label, float* v, float v_min, float v_max,
	ImU32 color = ChineseColors::WeChatGreen, const char* format = "%.0f") {
	ImVec4 colorVec = ImColor(color);

	ImGui::PushStyleColor(ImGuiCol_FrameBg, IM_COL32(240, 240, 240, 255));
	ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, IM_COL32(230, 230, 230, 255));
	ImGui::PushStyleColor(ImGuiCol_FrameBgActive, IM_COL32(220, 220, 220, 255));
	ImGui::PushStyleColor(ImGuiCol_SliderGrab, color);
	ImGui::PushStyleColor(ImGuiCol_SliderGrabActive, ImGui::GetColorU32(DarkenColor(colorVec, 0.1f)));
	ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 6.0f);
	ImGui::PushStyleVar(ImGuiStyleVar_GrabMinSize, 16.0f);

	ImGui::PushStyleColor(ImGuiCol_Text, ChineseColors::TextDark);
	ImGui::PushFont(ImGui::GetIO().Fonts->Fonts[0]);

	bool changed = ImGui::SliderFloat(label, v, v_min, v_max, format);

	ImGui::PopFont();
	ImGui::PopStyleColor();
	ImGui::PopStyleVar(2);
	ImGui::PopStyleColor(5);

	return changed;
}

inline void ChineseProgressBar(float value, const char* label = nullptr,
	ImU32 color = ChineseColors::WeChatGreen,
	const ImVec2& size = ImVec2(200.0f, 12.0f)) {
	float normalized = ImClamp(value / 100.0f, 0.0f, 1.0f);
	auto drawList = ImGui::GetWindowDrawList();
	auto pos = ImGui::GetCursorScreenPos();


	drawList->AddRectFilled(pos, ImVec2(pos.x + size.x, pos.y + size.y),
		IM_COL32(240, 240, 240, 255), 6.0f);

	if (normalized > 0.0f) {
		ImVec4 colorVec = ImColor(color);
		ImU32 startColor = ImGui::GetColorU32(colorVec);
		ImU32 endColor = ImGui::GetColorU32(DarkenColor(colorVec, 0.2f));

		drawList->AddRectFilledMultiColor(
			pos, ImVec2(pos.x + size.x * normalized, pos.y + size.y),
			startColor, startColor, endColor, endColor
		);
		drawList->AddRect(pos, ImVec2(pos.x + size.x * normalized, pos.y + size.y),
			IM_COL32(255, 255, 255, 30), 6.0f);
	}

	char text[16];
	snprintf(text, sizeof(text), "%.0f%%", value);

	ImVec2 textSize = ImGui::CalcTextSize(text);
	ImVec2 textPos(
		pos.x + (size.x - textSize.x) * 0.5f,
		pos.y + (size.y - textSize.y) * 0.5f
	);

	drawList->AddText(textPos, IM_COL32(255, 255, 255, 220), text);

	if (label) {
		ImGui::SetCursorScreenPos(ImVec2(pos.x, pos.y - ImGui::GetTextLineHeight() - 6.0f));
		ImGui::TextColored(ImColor(ChineseColors::TextLight), "%s", label);
	}

	ImGui::SetCursorScreenPos(ImVec2(pos.x, pos.y + size.y + 8.0f));
}

inline void ChineseSeparatorText(const char* text) {
	ImGui::PushStyleColor(ImGuiCol_Text, ChineseColors::TextLight);
	ImGui::PushStyleVar(ImGuiStyleVar_SeparatorTextPadding, ImVec2(0.0f, 6.0f));
	ImGui::PushStyleVar(ImGuiStyleVar_SeparatorTextBorderSize, 1.0f);

	ImGui::SeparatorText(text);

	ImGui::PopStyleVar(2);
	ImGui::PopStyleColor();
}

inline void ChineseBadge(int count, ImU32 color = ChineseColors::TencentRed,
	const ImVec2& posOffset = ImVec2(0, 0)) {
	if (count <= 0) return;

	auto drawList = ImGui::GetWindowDrawList();
	ImVec2 pos = ImGui::GetItemRectMax();
	pos.x += posOffset.x;
	pos.y += posOffset.y;

	char countText[16];
	snprintf(countText, sizeof(countText), "%d", count);

	ImVec2 textSize = ImGui::CalcTextSize(countText);
	float radius = ImMax(textSize.x, textSize.y) * 0.6f + 4.0f;

	drawList->AddCircleFilled(pos, radius, color);
	drawList->AddText(ImVec2(pos.x - textSize.x * 0.5f, pos.y - textSize.y * 0.5f),
		IM_COL32(255, 255, 255, 255), countText);
}


namespace NeoColors {
	constexpr ImU32 CyberBlue = IM_COL32(0, 200, 255, 255);     
	constexpr ImU32 NeonPink = IM_COL32(255, 20, 147, 255);     
	constexpr ImU32 ElectricPurple = IM_COL32(138, 43, 226, 255); 
	constexpr ImU32 MatrixGreen = IM_COL32(0, 255, 127, 255);  
	constexpr ImU32 GoldSpark = IM_COL32(255, 215, 0, 255);    

	constexpr ImU32 DarkBg = IM_COL32(15, 15, 25, 255);         
	constexpr ImU32 CardBg = IM_COL32(25, 25, 35, 255);         
	constexpr ImU32 LightCard = IM_COL32(40, 40, 50, 255);      
	constexpr ImU32 BorderGlow = IM_COL32(100, 100, 150, 100);  
}

static std::map<ImGuiID, float> animValues;
static std::map<ImGuiID, ImVec2> pulseValues;

inline float GetAnimValue(ImGuiID id, float target, float speed = 0.1f) {
	if (animValues.find(id) == animValues.end()) {
		animValues[id] = target;
	}
	animValues[id] = ImLerp(animValues[id], target, speed);
	return animValues[id];
}

inline ImVec4 GetPulseEffect(ImGuiID id, ImVec4 baseColor, float intensity = 0.2f) {
	if (pulseValues.find(id) == pulseValues.end()) {
		pulseValues[id] = ImVec2(0, 0);
	}

	float time = ImGui::GetTime();
	pulseValues[id].x = sin(time * 3.0f) * intensity;
	pulseValues[id].y = cos(time * 2.5f) * intensity;

	return ImVec4(
		ImClamp(baseColor.x + pulseValues[id].x, 0.0f, 1.0f),
		ImClamp(baseColor.y + pulseValues[id].y, 0.0f, 1.0f),
		baseColor.z,
		baseColor.w
	);
}

inline bool NeoCard(const char* label, const ImVec2& size = ImVec2(0, 0), bool centerContent = true) {
	ImGui::PushID(label);
	ImGuiID id = ImGui::GetID(label);

	ImGui::PushStyleColor(ImGuiCol_ChildBg, NeoColors::CardBg);
	ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 12.0f);
	ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(20.0f, 16.0f));

	if (centerContent) {
		ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
	}

	auto drawList = ImGui::GetWindowDrawList();
	ImVec2 min = ImGui::GetCursorScreenPos();

	bool open = ImGui::BeginChild(label, size, true,
		centerContent ? ImGuiWindowFlags_AlwaysAutoResize : 0);

	if (open) {
		ImVec2 max = ImVec2(min.x + ImGui::GetWindowWidth(), min.y + ImGui::GetWindowHeight());

		// Borda glow animada
		float glowIntensity = (sin(ImGui::GetTime() * 2.0f) + 1.0f) * 0.5f;
		drawList->AddRect(min, max, ImGui::GetColorU32(NeoColors::BorderGlow), 12.0f, 0, 2.0f + glowIntensity);

		if (centerContent) {
			ImGui::SetCursorPosX((ImGui::GetWindowWidth() - ImGui::GetContentRegionAvail().x) * 0.5f);
		}
	}

	ImGui::EndChild();
	ImGui::PopStyleVar(centerContent ? 3 : 2);
	ImGui::PopStyleColor();
	ImGui::PopID();

	return open;
}

inline bool NeoButton(const char* label, ImU32 color = NeoColors::CyberBlue, const ImVec2& size = ImVec2(0, 0)) {
	ImGui::PushID(label);
	ImGuiID id = ImGui::GetID(label);

	ImVec4 colorVec = ImColor(color);
	bool isHovered = ImGui::IsItemHovered();
	float anim = GetAnimValue(id, isHovered ? 1.0f : 0.0f, 0.2f);


	ImVec4 hoverColor = ImVec4(
		ImMin(1.0f, colorVec.x + 0.3f),
		ImMin(1.0f, colorVec.y + 0.3f),
		ImMin(1.0f, colorVec.z + 0.3f),
		colorVec.w
	);

	ImGui::PushStyleColor(ImGuiCol_Button, ImGui::GetColorU32(colorVec));
	ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImGui::GetColorU32(ImVec4(colorVec.x * 0.7f, colorVec.y * 0.7f, colorVec.z * 0.7f, colorVec.w)));
	ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(255, 255, 255, 255));

	ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 8.0f);
	ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(24.0f, 12.0f));
	ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, anim * 2.0f);

	bool clicked = ImGui::Button(label, size);

	if (anim > 0.1f) {
		auto drawList = ImGui::GetWindowDrawList();
		ImVec2 min = ImGui::GetItemRectMin();
		ImVec2 max = ImGui::GetItemRectMax();

		drawList->AddRect(min, max, ImGui::GetColorU32(ImVec4(colorVec.x, colorVec.y, colorVec.z, anim * 0.5f)),
			8.0f, 0, 2.0f + anim * 3.0f);
	}

	ImGui::PopStyleVar(3);
	ImGui::PopStyleColor(4);
	ImGui::PopID();

	return clicked;
}

inline bool NeoCheckbox(const char* label, bool* v, ImU32 color = NeoColors::CyberBlue) {
	ImGui::PushID(label);
	ImGuiID id = ImGui::GetID(label);

	ImVec2 pos = ImGui::GetCursorScreenPos();
	float height = ImGui::GetFrameHeight();
	float width = height * 1.6f;

	ImGui::InvisibleButton("neo_checkbox", ImVec2(width + ImGui::CalcTextSize(label).x + 8.0f, height));
	if (ImGui::IsItemClicked()) *v = !*v;

	float anim = GetAnimValue(id, *v ? 1.0f : 0.0f, 0.15f);

	auto drawList = ImGui::GetWindowDrawList();
	ImVec4 colorVec = ImColor(color);

	drawList->AddRectFilled(pos, ImVec2(pos.x + width, pos.y + height),
		IM_COL32(60, 60, 80, 255), height * 0.5f);

	float circlePosX = ImLerp(pos.x + height * 0.5f, pos.x + width - height * 0.5f, anim);
	ImU32 circleColor = ImGui::GetColorU32(ImVec4(colorVec.x, colorVec.y, colorVec.z, anim));

	drawList->AddCircleFilled(ImVec2(circlePosX, pos.y + height * 0.5f),
		height * 0.4f, circleColor);


	if (anim > 0.0f) {
		drawList->AddCircle(ImVec2(circlePosX, pos.y + height * 0.5f),
			height * 0.4f + anim * 3.0f,
			ImGui::GetColorU32(ImVec4(colorVec.x, colorVec.y, colorVec.z, anim * 0.3f)));
	}


	ImGui::SameLine();
	ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 8.0f);
	ImGui::Text("%s", label);

	ImGui::PopID();
	return *v;
}

inline bool NeoSliderFloat(const char* label, float* v, float v_min, float v_max,
	ImU32 color = NeoColors::CyberBlue, const char* format = "%.1f") {
	ImGui::PushID(label);
	ImGuiID id = ImGui::GetID(label);

	ImVec4 colorVec = ImColor(color);
	bool isActive = ImGui::IsItemActive();
	float anim = GetAnimValue(id, isActive ? 1.0f : 0.0f, 0.1f);

	ImGui::PushStyleColor(ImGuiCol_FrameBg, IM_COL32(60, 60, 80, 255));
	ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, IM_COL32(80, 80, 100, 255));
	ImGui::PushStyleColor(ImGuiCol_FrameBgActive, IM_COL32(100, 100, 120, 255));
	ImGui::PushStyleColor(ImGuiCol_SliderGrab, ImGui::GetColorU32(colorVec));
	ImGui::PushStyleColor(ImGuiCol_SliderGrabActive, ImGui::GetColorU32(ImVec4(colorVec.x * 0.8f, colorVec.y * 0.8f, colorVec.z * 0.8f, colorVec.w)));

	ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 6.0f);
	ImGui::PushStyleVar(ImGuiStyleVar_GrabMinSize, 16.0f + anim * 4.0f);

	ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(220, 220, 220, 255));

	bool changed = ImGui::SliderFloat(label, v, v_min, v_max, format);

	if (anim > 0.0f) {
		auto drawList = ImGui::GetWindowDrawList();
		ImVec2 min = ImGui::GetItemRectMin();
		ImVec2 max = ImGui::GetItemRectMax();

		drawList->AddRect(min, max, ImGui::GetColorU32(ImVec4(colorVec.x, colorVec.y, colorVec.z, anim * 0.3f)),
			6.0f, 0, 1.0f + anim * 2.0f);
	}

	ImGui::PopStyleColor();
	ImGui::PopStyleVar(2);
	ImGui::PopStyleColor(5);
	ImGui::PopID();

	return changed;
}

inline void NeoProgressBar(float value, const char* label = nullptr,
	ImU32 color = NeoColors::CyberBlue,
	const ImVec2& size = ImVec2(200.0f, 16.0f)) {
	float normalized = ImClamp(value / 100.0f, 0.0f, 1.0f);
	auto drawList = ImGui::GetWindowDrawList();
	auto pos = ImGui::GetCursorScreenPos();

	drawList->AddRectFilled(pos, ImVec2(pos.x + size.x, pos.y + size.y),
		IM_COL32(60, 60, 80, 255), 8.0f);

	if (normalized > 0.0f) {
		ImVec4 colorVec = ImColor(color);

		drawList->AddRectFilledMultiColor(
			pos, ImVec2(pos.x + size.x * normalized, pos.y + size.y),
			ImGui::GetColorU32(ImVec4(colorVec.x, colorVec.y, colorVec.z, 0.8f)),
			ImGui::GetColorU32(ImVec4(colorVec.x, colorVec.y, colorVec.z, 0.8f)),
			ImGui::GetColorU32(ImVec4(colorVec.x * 0.7f, colorVec.y * 0.7f, colorVec.z * 0.7f, 0.8f)),
			ImGui::GetColorU32(ImVec4(colorVec.x * 0.7f, colorVec.y * 0.7f, colorVec.z * 0.7f, 0.8f))
		);

		float scanPos = fmod(ImGui::GetTime() * 100.0f, size.x * normalized);
		drawList->AddRectFilled(
			ImVec2(pos.x + scanPos - 10.0f, pos.y),
			ImVec2(pos.x + scanPos + 10.0f, pos.y + size.y),
			IM_COL32(255, 255, 255, 50),
			4.0f
		);
	}

	char text[16];
	snprintf(text, sizeof(text), "%.0f%%", value);

	ImVec2 textSize = ImGui::CalcTextSize(text);
	ImVec2 textPos(
		pos.x + (size.x - textSize.x) * 0.5f,
		pos.y + (size.y - textSize.y) * 0.5f
	);

	drawList->AddText(textPos, IM_COL32(255, 255, 255, 220), text);

	if (label) {
		ImGui::SetCursorScreenPos(ImVec2(pos.x, pos.y - ImGui::GetTextLineHeight() - 6.0f));
		ImGui::TextColored(ImColor(220, 220, 220, 255), "%s", label);
	}

	ImGui::SetCursorScreenPos(ImVec2(pos.x, pos.y + size.y + 8.0f));
}



inline void embraceTheDarkness()
{
	ImVec4* colors = ImGui::GetStyle().Colors;
	colors[ImGuiCol_Text] = ImVec4(1.00f, 1.00f, 1.00f, 1.00f);
	colors[ImGuiCol_TextDisabled] = ImVec4(0.50f, 0.50f, 0.50f, 1.00f);
	colors[ImGuiCol_WindowBg] = ImVec4(0.10f, 0.10f, 0.10f, 1.00f);
	colors[ImGuiCol_ChildBg] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
	colors[ImGuiCol_PopupBg] = ImVec4(0.19f, 0.19f, 0.19f, 0.92f);
	colors[ImGuiCol_Border] = ImVec4(0.19f, 0.19f, 0.19f, 0.29f);
	colors[ImGuiCol_BorderShadow] = ImVec4(0.00f, 0.00f, 0.00f, 0.24f);
	colors[ImGuiCol_FrameBg] = ImVec4(0.05f, 0.05f, 0.05f, 0.54f);
	colors[ImGuiCol_FrameBgHovered] = ImVec4(0.19f, 0.19f, 0.19f, 0.54f);
	colors[ImGuiCol_FrameBgActive] = ImVec4(0.20f, 0.22f, 0.23f, 1.00f);
	colors[ImGuiCol_TitleBg] = ImVec4(0.00f, 0.00f, 0.00f, 1.00f);
	colors[ImGuiCol_TitleBgActive] = ImVec4(0.06f, 0.06f, 0.06f, 1.00f);
	colors[ImGuiCol_TitleBgCollapsed] = ImVec4(0.00f, 0.00f, 0.00f, 1.00f);
	colors[ImGuiCol_MenuBarBg] = ImVec4(0.14f, 0.14f, 0.14f, 1.00f);
	colors[ImGuiCol_ScrollbarBg] = ImVec4(0.05f, 0.05f, 0.05f, 0.54f);
	colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.34f, 0.34f, 0.34f, 0.54f);
	colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.40f, 0.40f, 0.40f, 0.54f);
	colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.56f, 0.56f, 0.56f, 0.54f);
	colors[ImGuiCol_CheckMark] = ImVec4(0.33f, 0.67f, 0.86f, 1.00f);
	colors[ImGuiCol_SliderGrab] = ImVec4(0.34f, 0.34f, 0.34f, 0.54f);
	colors[ImGuiCol_SliderGrabActive] = ImVec4(0.56f, 0.56f, 0.56f, 0.54f);
	colors[ImGuiCol_Button] = ImVec4(0.05f, 0.05f, 0.05f, 0.54f);
	colors[ImGuiCol_ButtonHovered] = ImVec4(0.19f, 0.19f, 0.19f, 0.54f);
	colors[ImGuiCol_ButtonActive] = ImVec4(0.20f, 0.22f, 0.23f, 1.00f);
	colors[ImGuiCol_Header] = ImVec4(0.00f, 0.00f, 0.00f, 0.52f);
	colors[ImGuiCol_HeaderHovered] = ImVec4(0.00f, 0.00f, 0.00f, 0.36f);
	colors[ImGuiCol_HeaderActive] = ImVec4(0.20f, 0.22f, 0.23f, 0.33f);
	colors[ImGuiCol_Separator] = ImVec4(0.28f, 0.28f, 0.28f, 0.29f);
	colors[ImGuiCol_SeparatorHovered] = ImVec4(0.44f, 0.44f, 0.44f, 0.29f);
	colors[ImGuiCol_SeparatorActive] = ImVec4(0.40f, 0.44f, 0.47f, 1.00f);
	colors[ImGuiCol_ResizeGrip] = ImVec4(0.28f, 0.28f, 0.28f, 0.29f);
	colors[ImGuiCol_ResizeGripHovered] = ImVec4(0.44f, 0.44f, 0.44f, 0.29f);
	colors[ImGuiCol_ResizeGripActive] = ImVec4(0.40f, 0.44f, 0.47f, 1.00f);
	colors[ImGuiCol_Tab] = ImVec4(0.00f, 0.00f, 0.00f, 0.52f);
	colors[ImGuiCol_TabHovered] = ImVec4(0.14f, 0.14f, 0.14f, 1.00f);
	colors[ImGuiCol_TabActive] = ImVec4(0.20f, 0.20f, 0.20f, 0.36f);
	colors[ImGuiCol_TabUnfocused] = ImVec4(0.00f, 0.00f, 0.00f, 0.52f);
	colors[ImGuiCol_TabUnfocusedActive] = ImVec4(0.14f, 0.14f, 0.14f, 1.00f);
	colors[ImGuiCol_PlotLines] = ImVec4(1.00f, 0.00f, 0.00f, 1.00f);
	colors[ImGuiCol_PlotLinesHovered] = ImVec4(1.00f, 0.00f, 0.00f, 1.00f);
	colors[ImGuiCol_PlotHistogram] = ImVec4(1.00f, 0.00f, 0.00f, 1.00f);
	colors[ImGuiCol_PlotHistogramHovered] = ImVec4(1.00f, 0.00f, 0.00f, 1.00f);
	colors[ImGuiCol_TableHeaderBg] = ImVec4(0.00f, 0.00f, 0.00f, 0.52f);
	colors[ImGuiCol_TableBorderStrong] = ImVec4(0.00f, 0.00f, 0.00f, 0.52f);
	colors[ImGuiCol_TableBorderLight] = ImVec4(0.28f, 0.28f, 0.28f, 0.29f);
	colors[ImGuiCol_TableRowBg] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
	colors[ImGuiCol_TableRowBgAlt] = ImVec4(1.00f, 1.00f, 1.00f, 0.06f);
	colors[ImGuiCol_TextSelectedBg] = ImVec4(0.20f, 0.22f, 0.23f, 1.00f);
	colors[ImGuiCol_DragDropTarget] = ImVec4(0.33f, 0.67f, 0.86f, 1.00f);
	colors[ImGuiCol_NavHighlight] = ImVec4(1.00f, 0.00f, 0.00f, 1.00f);
	colors[ImGuiCol_NavWindowingHighlight] = ImVec4(1.00f, 0.00f, 0.00f, 0.70f);
	colors[ImGuiCol_NavWindowingDimBg] = ImVec4(1.00f, 0.00f, 0.00f, 0.20f);
	colors[ImGuiCol_ModalWindowDimBg] = ImVec4(1.00f, 0.00f, 0.00f, 0.35f);

	ImGuiStyle& style = ImGui::GetStyle();
	style.WindowPadding = ImVec2(8.00f, 8.00f);
	style.FramePadding = ImVec2(5.00f, 2.00f);
	style.CellPadding = ImVec2(6.00f, 6.00f);
	style.ItemSpacing = ImVec2(6.00f, 6.00f);
	style.ItemInnerSpacing = ImVec2(6.00f, 6.00f);
	style.TouchExtraPadding = ImVec2(0.00f, 0.00f);
	style.IndentSpacing = 25;
	style.ScrollbarSize = 15;
	style.GrabMinSize = 10;
	style.WindowBorderSize = 1;
	style.ChildBorderSize = 1;
	style.PopupBorderSize = 1;
	style.FrameBorderSize = 1;
	style.TabBorderSize = 1;
	style.WindowRounding = 7;
	style.ChildRounding = 4;
	style.FrameRounding = 3;
	style.PopupRounding = 4;
	style.ScrollbarRounding = 9;
	style.GrabRounding = 3;
	style.LogSliderDeadzone = 4;
	style.TabRounding = 4;
}

inline void Themetwo()
{
	ImGuiStyle& style = ImGui::GetStyle();
	ImVec4* colors = style.Colors;

	colors[ImGuiCol_WindowBg] = ImVec4(0.12f, 0.14f, 0.17f, 1.00f);
	colors[ImGuiCol_Header] = ImVec4(0.20f, 0.24f, 0.29f, 1.00f); 
	colors[ImGuiCol_HeaderHovered] = ImVec4(0.25f, 0.30f, 0.35f, 1.00f);
	colors[ImGuiCol_Button] = ImVec4(0.20f, 0.22f, 0.25f, 1.00f); 
	colors[ImGuiCol_ButtonHovered] = ImVec4(0.30f, 0.32f, 0.38f, 1.00f);
	colors[ImGuiCol_ButtonActive] = ImVec4(0.10f, 0.25f, 0.30f, 1.00f);
	colors[ImGuiCol_FrameBg] = ImVec4(0.18f, 0.20f, 0.23f, 1.00f); 
	colors[ImGuiCol_FrameBgHovered] = ImVec4(0.25f, 0.30f, 0.33f, 1.00f);
	colors[ImGuiCol_FrameBgActive] = ImVec4(0.30f, 0.35f, 0.39f, 1.00f);

	style.WindowRounding = 5.0f;   
	style.FrameRounding = 4.0f;  
	style.ScrollbarRounding = 12.0f;
	style.GrabRounding = 4.0f;  
}



inline void activateImGuiStyle()
{
	ImGuiStyle& style = ImGui::GetStyle();
	style.WindowRounding = 5.3f;
	style.FrameRounding = 2.3f;
	style.ScrollbarRounding = 0;

	style.Colors[ImGuiCol_Text] = ImVec4(0.90f, 0.90f, 0.90f, 0.90f);
	style.Colors[ImGuiCol_TextDisabled] = ImVec4(0.60f, 0.60f, 0.60f, 1.00f);
	style.Colors[ImGuiCol_WindowBg] = ImVec4(0.09f, 0.09f, 0.15f, 1.00f);
	style.Colors[ImGuiCol_PopupBg] = ImVec4(0.05f, 0.05f, 0.10f, 0.85f);
	style.Colors[ImGuiCol_Border] = ImVec4(0.70f, 0.70f, 0.70f, 0.65f);
	style.Colors[ImGuiCol_BorderShadow] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
	style.Colors[ImGuiCol_FrameBg] = ImVec4(0.00f, 0.00f, 0.01f, 1.00f);
	style.Colors[ImGuiCol_FrameBgHovered] = ImVec4(0.90f, 0.80f, 0.80f, 0.40f);
	style.Colors[ImGuiCol_FrameBgActive] = ImVec4(0.90f, 0.65f, 0.65f, 0.45f);
	style.Colors[ImGuiCol_TitleBg] = ImVec4(0.00f, 0.00f, 0.00f, 0.83f);
	style.Colors[ImGuiCol_TitleBgCollapsed] = ImVec4(0.40f, 0.40f, 0.80f, 0.20f);
	style.Colors[ImGuiCol_TitleBgActive] = ImVec4(0.00f, 0.00f, 0.00f, 0.87f);
	style.Colors[ImGuiCol_MenuBarBg] = ImVec4(0.01f, 0.01f, 0.02f, 0.80f);
	style.Colors[ImGuiCol_ScrollbarBg] = ImVec4(0.20f, 0.25f, 0.30f, 0.60f);
	style.Colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.55f, 0.53f, 0.55f, 0.51f);
	style.Colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.56f, 0.56f, 0.56f, 1.00f);
	style.Colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.56f, 0.56f, 0.56f, 0.91f);

	style.Colors[ImGuiCol_CheckMark] = ImVec4(0.90f, 0.90f, 0.90f, 0.83f);
	style.Colors[ImGuiCol_SliderGrab] = ImVec4(0.70f, 0.70f, 0.70f, 0.62f);
	style.Colors[ImGuiCol_SliderGrabActive] = ImVec4(0.30f, 0.30f, 0.30f, 0.84f);
	style.Colors[ImGuiCol_Button] = ImVec4(0.48f, 0.72f, 0.89f, 0.49f);
	style.Colors[ImGuiCol_ButtonHovered] = ImVec4(0.50f, 0.69f, 0.99f, 0.68f);
	style.Colors[ImGuiCol_ButtonActive] = ImVec4(0.80f, 0.50f, 0.50f, 1.00f);
	style.Colors[ImGuiCol_Header] = ImVec4(0.30f, 0.69f, 1.00f, 0.53f);
	style.Colors[ImGuiCol_HeaderHovered] = ImVec4(0.44f, 0.61f, 0.86f, 1.00f);
	style.Colors[ImGuiCol_HeaderActive] = ImVec4(0.38f, 0.62f, 0.83f, 1.00f);

	style.Colors[ImGuiCol_ResizeGrip] = ImVec4(1.00f, 1.00f, 1.00f, 0.85f);
	style.Colors[ImGuiCol_ResizeGripHovered] = ImVec4(1.00f, 1.00f, 1.00f, 0.60f);
	style.Colors[ImGuiCol_ResizeGripActive] = ImVec4(1.00f, 1.00f, 1.00f, 0.90f);

	style.Colors[ImGuiCol_PlotLines] = ImVec4(1.00f, 1.00f, 1.00f, 1.00f);
	style.Colors[ImGuiCol_PlotLinesHovered] = ImVec4(0.90f, 0.70f, 0.00f, 1.00f);
	style.Colors[ImGuiCol_PlotHistogram] = ImVec4(0.90f, 0.70f, 0.00f, 1.00f);
	style.Colors[ImGuiCol_PlotHistogramHovered] = ImVec4(1.00f, 0.60f, 0.00f, 1.00f);
	style.Colors[ImGuiCol_TextSelectedBg] = ImVec4(0.00f, 0.00f, 1.00f, 0.35f);

}



inline void SetCartoonTheme() {
	ImGuiStyle& style = ImGui::GetStyle();
	ImVec4* colors = style.Colors;

	colors[ImGuiCol_Text] = ImVec4(0.00f, 0.00f, 0.00f, 1.00f);            
	colors[ImGuiCol_TextDisabled] = ImVec4(0.50f, 0.50f, 0.50f, 1.00f);    
	colors[ImGuiCol_WindowBg] = ImVec4(0.95f, 0.91f, 0.73f, 1.00f);        
	colors[ImGuiCol_ChildBg] = ImVec4(0.00f, 0.0f, 0.00f, 0.00f);          
	colors[ImGuiCol_PopupBg] = ImVec4(0.98f, 0.94f, 0.89f, 0.98f);         
	colors[ImGuiCol_Border] = ImVec4(0.00f, 0.00f, 0.00f, 1.00f);          
	colors[ImGuiCol_FrameBg] = ImVec4(0.98f, 0.78f, 0.18f, 1.00f);         
	colors[ImGuiCol_FrameBgHovered] = ImVec4(0.98f, 0.85f, 0.40f, 1.00f);  
	colors[ImGuiCol_FrameBgActive] = ImVec4(0.98f, 0.68f, 0.10f, 1.00f);   
	colors[ImGuiCol_TitleBg] = ImVec4(0.14f, 0.22f, 0.37f, 1.00f);         
	colors[ImGuiCol_TitleBgActive] = ImVec4(0.18f, 0.28f, 0.45f, 1.00f);   
	colors[ImGuiCol_Button] = ImVec4(0.20f, 0.72f, 0.72f, 1.00f);          
	colors[ImGuiCol_ButtonHovered] = ImVec4(0.25f, 0.85f, 0.85f, 1.00f);   
	colors[ImGuiCol_ButtonActive] = ImVec4(0.17f, 0.55f, 0.55f, 1.00f);    
	colors[ImGuiCol_Separator] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);       
	colors[ImGuiCol_CheckMark] = ImVec4(0.20f, 0.70f, 0.30f, 1.00f);       
	colors[ImGuiCol_SliderGrab] = ImVec4(0.20f, 0.60f, 0.80f, 1.00f);      
	colors[ImGuiCol_SliderGrabActive] = ImVec4(0.30f, 0.75f, 0.90f, 1.00f);

	style.FrameBorderSize = 2.0f;      
	style.WindowBorderSize = 2.0f;     
	style.FrameRounding = 10.0f;       
	style.GrabRounding = 8.0f;         
	style.WindowRounding = 12.0f;      
	style.PopupRounding = 10.0f;       
	style.ChildRounding = 8.0f;        

	style.ItemSpacing = ImVec2(10.0f, 8.0f);    
	style.WindowPadding = ImVec2(12.0f, 10.0f); 
	style.FramePadding = ImVec2(8.0f, 5.0f);    
}

inline void SetCartoonHudTheme() {
	ImGuiStyle& style = ImGui::GetStyle();
	ImVec4* colors = style.Colors;

	colors[ImGuiCol_Text] = ImVec4(1.00f, 1.00f, 1.00f, 1.00f); 
	colors[ImGuiCol_TextDisabled] = ImVec4(0.70f, 0.70f, 0.70f, 1.00f); 

	colors[ImGuiCol_WindowBg] = ImVec4(0.10f, 0.10f, 0.10f, 0.80f); 
	colors[ImGuiCol_ChildBg] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f); 
	colors[ImGuiCol_PopupBg] = ImVec4(0.15f, 0.15f, 0.15f, 0.95f);

	colors[ImGuiCol_Border] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f); 

	colors[ImGuiCol_FrameBg] = ImVec4(0.25f, 0.50f, 0.90f, 0.70f); 
	colors[ImGuiCol_FrameBgHovered] = ImVec4(0.30f, 0.60f, 1.00f, 0.85f);
	colors[ImGuiCol_FrameBgActive] = ImVec4(0.20f, 0.40f, 0.80f, 0.90f); 

	colors[ImGuiCol_TitleBg] = ImVec4(0.15f, 0.20f, 0.40f, 1.00f);
	colors[ImGuiCol_TitleBgActive] = ImVec4(0.20f, 0.30f, 0.55f, 1.00f);
	colors[ImGuiCol_TitleBgCollapsed] = ImVec4(0.10f, 0.10f, 0.10f, 0.75f);

	colors[ImGuiCol_Button] = ImVec4(0.20f, 0.70f, 0.30f, 1.00f);   
	colors[ImGuiCol_ButtonHovered] = ImVec4(0.30f, 0.85f, 0.40f, 1.00f);  
	colors[ImGuiCol_ButtonActive] = ImVec4(0.15f, 0.55f, 0.25f, 1.00f);

	colors[ImGuiCol_CheckMark] = ImVec4(1.00f, 0.85f, 0.00f, 1.00f);
	colors[ImGuiCol_SliderGrab] = ImVec4(0.90f, 0.60f, 0.15f, 1.00f);
	colors[ImGuiCol_SliderGrabActive] = ImVec4(1.00f, 0.75f, 0.25f, 1.00f);

	colors[ImGuiCol_Separator] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
	colors[ImGuiCol_SeparatorHovered] = ImVec4(1.00f, 1.00f, 1.00f, 0.90f);

	style.FrameBorderSize = 2.0f; 
	style.WindowBorderSize = 2.0f;
	style.FrameRounding = 8.0f;   
	style.GrabRounding = 6.0f;
	style.WindowRounding = 10.0f;
	style.PopupRounding = 8.0f;
	style.ChildRounding = 6.0f;

	style.ItemSpacing = ImVec2(10.0f, 6.0f); 
	style.WindowPadding = ImVec2(12.0f, 10.0f);
	style.FramePadding = ImVec2(8.0f, 5.0f);
}



inline void SetElegantTheme() {
	ImGuiStyle& style = ImGui::GetStyle();
	ImVec4* colors = style.Colors;

	colors[ImGuiCol_Text] = ImVec4(0.95f, 0.96f, 0.98f, 1.00f);              
	colors[ImGuiCol_TextDisabled] = ImVec4(0.50f, 0.50f, 0.50f, 1.00f);      
	colors[ImGuiCol_WindowBg] = ImVec4(0.12f, 0.14f, 0.24f, 1.00f);          
	colors[ImGuiCol_ChildBg] = ImVec4(0.14f, 0.16f, 0.26f, 1.00f);           
	colors[ImGuiCol_PopupBg] = ImVec4(0.10f, 0.12f, 0.20f, 0.92f);           
	colors[ImGuiCol_Border] = ImVec4(0.25f, 0.25f, 0.45f, 0.60f);            
	colors[ImGuiCol_BorderShadow] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);      
	colors[ImGuiCol_FrameBg] = ImVec4(0.18f, 0.20f, 0.30f, 1.00f);           
	colors[ImGuiCol_FrameBgHovered] = ImVec4(0.28f, 0.30f, 0.40f, 1.00f);    
	colors[ImGuiCol_FrameBgActive] = ImVec4(0.36f, 0.38f, 0.48f, 1.00f);     
	colors[ImGuiCol_TitleBg] = ImVec4(0.10f, 0.12f, 0.20f, 1.00f);           
	colors[ImGuiCol_TitleBgActive] = ImVec4(0.20f, 0.22f, 0.40f, 1.00f);     
	colors[ImGuiCol_TitleBgCollapsed] = ImVec4(0.08f, 0.08f, 0.16f, 0.75f);  
	colors[ImGuiCol_MenuBarBg] = ImVec4(0.15f, 0.18f, 0.28f, 1.00f);         
	colors[ImGuiCol_ScrollbarBg] = ImVec4(0.08f, 0.10f, 0.15f, 0.75f);       
	colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.20f, 0.25f, 0.35f, 0.75f);     
	colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.30f, 0.35f, 0.45f, 0.80f);
	colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.40f, 0.45f, 0.55f, 0.80f); 
	colors[ImGuiCol_CheckMark] = ImVec4(0.22f, 0.90f, 0.62f, 1.00f);         
	colors[ImGuiCol_SliderGrab] = ImVec4(0.24f, 0.80f, 0.70f, 1.00f);        
	colors[ImGuiCol_SliderGrabActive] = ImVec4(0.26f, 0.90f, 0.80f, 1.00f);  
	colors[ImGuiCol_Button] = ImVec4(0.20f, 0.25f, 0.38f, 1.00f);            
	colors[ImGuiCol_ButtonHovered] = ImVec4(0.30f, 0.35f, 0.50f, 1.00f);     
	colors[ImGuiCol_ButtonActive] = ImVec4(0.16f, 0.20f, 0.34f, 1.00f);      
	colors[ImGuiCol_Header] = ImVec4(0.18f, 0.24f, 0.38f, 1.00f);            
	colors[ImGuiCol_HeaderHovered] = ImVec4(0.28f, 0.34f, 0.48f, 1.00f);     
	colors[ImGuiCol_HeaderActive] = ImVec4(0.22f, 0.30f, 0.45f, 1.00f);      
	colors[ImGuiCol_Separator] = ImVec4(0.25f, 0.25f, 0.45f, 1.00f);         
	colors[ImGuiCol_SeparatorHovered] = ImVec4(0.40f, 0.40f, 0.60f, 1.00f);  
	colors[ImGuiCol_SeparatorActive] = ImVec4(0.45f, 0.45f, 0.65f, 1.00f);   
	colors[ImGuiCol_Tab] = ImVec4(0.15f, 0.18f, 0.28f, 1.00f);               
	colors[ImGuiCol_TabHovered] = ImVec4(0.25f, 0.30f, 0.45f, 1.00f);        
	colors[ImGuiCol_TabActive] = ImVec4(0.20f, 0.25f, 0.38f, 1.00f);         
	colors[ImGuiCol_TabUnfocused] = ImVec4(0.15f, 0.15f, 0.20f, 1.00f);      
	colors[ImGuiCol_TabUnfocusedActive] = ImVec4(0.20f, 0.22f, 0.28f, 1.00f);


	style.FrameRounding = 8.0f;         
	style.GrabRounding = 8.0f;          
	style.WindowRounding = 12.0f;       
	style.PopupRounding = 10.0f;        
	style.ChildRounding = 8.0f;         
	style.ScrollbarRounding = 12.0f;    
	style.TabRounding = 8.0f;           
	style.ItemSpacing = ImVec2(10.0f, 8.0f);      
	style.WindowPadding = ImVec2(12.0f, 10.0f);   
	style.FramePadding = ImVec2(8.0f, 6.0f);      
	style.ScrollbarSize = 16.0f;                  
}


inline void SetRetro2010Theme() {
	ImGuiStyle& style = ImGui::GetStyle();
	ImVec4* colors = style.Colors;

	colors[ImGuiCol_Text] = ImVec4(0.90f, 0.90f, 0.90f, 1.00f);             
	colors[ImGuiCol_TextDisabled] = ImVec4(0.60f, 0.60f, 0.60f, 1.00f);     
	colors[ImGuiCol_WindowBg] = ImVec4(0.17f, 0.17f, 0.17f, 1.00f);         
	colors[ImGuiCol_ChildBg] = ImVec4(0.15f, 0.15f, 0.15f, 1.00f);          
	colors[ImGuiCol_PopupBg] = ImVec4(0.19f, 0.19f, 0.19f, 0.95f);          
	colors[ImGuiCol_Border] = ImVec4(0.40f, 0.40f, 0.40f, 1.00f);           
	colors[ImGuiCol_FrameBg] = ImVec4(0.28f, 0.28f, 0.28f, 1.00f);          
	colors[ImGuiCol_FrameBgHovered] = ImVec4(0.35f, 0.35f, 0.35f, 1.00f);   
	colors[ImGuiCol_FrameBgActive] = ImVec4(0.40f, 0.40f, 0.40f, 1.00f);    
	colors[ImGuiCol_TitleBg] = ImVec4(0.13f, 0.13f, 0.13f, 1.00f);          
	colors[ImGuiCol_TitleBgActive] = ImVec4(0.16f, 0.16f, 0.16f, 1.00f);    
	colors[ImGuiCol_TitleBgCollapsed] = ImVec4(0.13f, 0.13f, 0.13f, 0.75f); 
	colors[ImGuiCol_MenuBarBg] = ImVec4(0.20f, 0.20f, 0.20f, 1.00f);        
	colors[ImGuiCol_ScrollbarBg] = ImVec4(0.10f, 0.10f, 0.10f, 0.60f);      
	colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.40f, 0.40f, 0.40f, 1.00f);    
	colors[ImGuiCol_SliderGrab] = ImVec4(0.25f, 0.50f, 0.80f, 1.00f);       
	colors[ImGuiCol_Button] = ImVec4(0.25f, 0.25f, 0.25f, 1.00f);           
	colors[ImGuiCol_ButtonHovered] = ImVec4(0.35f, 0.35f, 0.35f, 1.00f);    
	colors[ImGuiCol_ButtonActive] = ImVec4(0.40f, 0.40f, 0.40f, 1.00f);     
	colors[ImGuiCol_Header] = ImVec4(0.25f, 0.25f, 0.25f, 1.00f);           
	colors[ImGuiCol_HeaderHovered] = ImVec4(0.35f, 0.35f, 0.35f, 1.00f);    
	colors[ImGuiCol_HeaderActive] = ImVec4(0.40f, 0.40f, 0.40f, 1.00f);     
	colors[ImGuiCol_Separator] = ImVec4(0.40f, 0.40f, 0.40f, 1.00f);        
	colors[ImGuiCol_Tab] = ImVec4(0.20f, 0.20f, 0.20f, 1.00f);              
	colors[ImGuiCol_TabHovered] = ImVec4(0.28f, 0.28f, 0.28f, 1.00f);       
	colors[ImGuiCol_TabActive] = ImVec4(0.30f, 0.30f, 0.30f, 1.00f);        
	colors[ImGuiCol_TabUnfocused] = ImVec4(0.20f, 0.20f, 0.20f, 1.00f);     
	colors[ImGuiCol_TabUnfocusedActive] = ImVec4(0.28f, 0.28f, 0.28f, 1.00f);

	style.FrameRounding = 0.0f;         
	style.GrabRounding = 0.0f;          
	style.WindowRounding = 0.0f;        
	style.PopupRounding = 0.0f;         
	style.ChildRounding = 0.0f;         
	style.ScrollbarRounding = 0.0f;     
	style.TabRounding = 0.0f;           

	style.ItemSpacing = ImVec2(8.0f, 4.0f);      
	style.WindowPadding = ImVec2(10.0f, 10.0f);  
	style.FramePadding = ImVec2(4.0f, 3.0f);     
	style.ScrollbarSize = 14.0f;                 
}


inline void newStyleHaha()
{
	ImGuiStyle& style = ImGui::GetStyle();
	ImVec4* colors = style.Colors;

	ImVec4 bgColor = ImVec4(0.10f, 0.105f, 0.11f, 1.00f);
	ImVec4 lightBgColor = ImVec4(0.15f, 0.16f, 0.17f, 1.00f);
	ImVec4 panelColor = ImVec4(0.17f, 0.18f, 0.19f, 1.00f);
	ImVec4 panelHoverColor = ImVec4(0.20f, 0.22f, 0.24f, 1.00f);
	ImVec4 panelActiveColor = ImVec4(0.23f, 0.26f, 0.29f, 1.00f);
	ImVec4 textColor = ImVec4(0.86f, 0.87f, 0.88f, 1.00f);
	ImVec4 textDisabledColor = ImVec4(0.50f, 0.50f, 0.50f, 1.00f);
	ImVec4 borderColor = ImVec4(0.14f, 0.16f, 0.18f, 1.00f);

	colors[ImGuiCol_Text] = textColor;
	colors[ImGuiCol_TextDisabled] = textDisabledColor;

	colors[ImGuiCol_WindowBg] = bgColor;
	colors[ImGuiCol_ChildBg] = bgColor;
	colors[ImGuiCol_PopupBg] = bgColor;
	colors[ImGuiCol_Border] = borderColor;
	colors[ImGuiCol_BorderShadow] = borderColor;

	colors[ImGuiCol_Header] = panelColor;
	colors[ImGuiCol_HeaderHovered] = panelHoverColor;
	colors[ImGuiCol_HeaderActive] = panelActiveColor;

	colors[ImGuiCol_Button] = panelColor;
	colors[ImGuiCol_ButtonHovered] = panelHoverColor;
	colors[ImGuiCol_ButtonActive] = panelActiveColor;

	colors[ImGuiCol_FrameBg] = lightBgColor;
	colors[ImGuiCol_FrameBgHovered] = panelHoverColor;
	colors[ImGuiCol_FrameBgActive] = panelActiveColor;

	colors[ImGuiCol_Tab] = panelColor;
	colors[ImGuiCol_TabHovered] = panelHoverColor;
	colors[ImGuiCol_TabActive] = panelActiveColor;
	colors[ImGuiCol_TabUnfocused] = panelColor;
	colors[ImGuiCol_TabUnfocusedActive] = panelHoverColor;

	colors[ImGuiCol_TitleBg] = bgColor;
	colors[ImGuiCol_TitleBgActive] = bgColor;
	colors[ImGuiCol_TitleBgCollapsed] = bgColor;

	colors[ImGuiCol_ScrollbarBg] = bgColor;
	colors[ImGuiCol_ScrollbarGrab] = panelColor;
	colors[ImGuiCol_ScrollbarGrabHovered] = panelHoverColor;
	colors[ImGuiCol_ScrollbarGrabActive] = panelActiveColor;

	colors[ImGuiCol_CheckMark] = ImVec4(0.26f, 0.59f, 0.98f, 1.00f);

	colors[ImGuiCol_SliderGrab] = panelHoverColor;
	colors[ImGuiCol_SliderGrabActive] = panelActiveColor;

	colors[ImGuiCol_ResizeGrip] = panelColor;
	colors[ImGuiCol_ResizeGripHovered] = panelHoverColor;
	colors[ImGuiCol_ResizeGripActive] = panelActiveColor;

	colors[ImGuiCol_Separator] = borderColor;
	colors[ImGuiCol_SeparatorHovered] = panelHoverColor;
	colors[ImGuiCol_SeparatorActive] = panelActiveColor;

	colors[ImGuiCol_PlotLines] = textColor;
	colors[ImGuiCol_PlotLinesHovered] = panelActiveColor;
	colors[ImGuiCol_PlotHistogram] = textColor;
	colors[ImGuiCol_PlotHistogramHovered] = panelActiveColor;

	colors[ImGuiCol_TextSelectedBg] = panelActiveColor;


	colors[ImGuiCol_ModalWindowDimBg] = ImVec4(0.10f, 0.105f, 0.11f, 0.5f);

	colors[ImGuiCol_TableHeaderBg] = panelColor;
	colors[ImGuiCol_TableBorderStrong] = borderColor;
	colors[ImGuiCol_TableBorderLight] = borderColor;
	colors[ImGuiCol_TableRowBg] = bgColor;
	colors[ImGuiCol_TableRowBgAlt] = lightBgColor;

	style.FrameBorderSize = 1.0f;
	style.FrameRounding = 2.0f;
	style.WindowBorderSize = 1.0f;
	style.PopupBorderSize = 1.0f;
	style.ScrollbarSize = 12.0f;
	style.ScrollbarRounding = 2.0f;
	style.GrabMinSize = 7.0f;
	style.GrabRounding = 2.0f;
	style.TabBorderSize = 1.0f;
	style.TabRounding = 2.0f;

	style.WindowPadding = ImVec2(5.0f, 5.0f);
	style.FramePadding = ImVec2(4.0f, 3.0f);
	style.ItemSpacing = ImVec2(6.0f, 4.0f);
	style.ItemInnerSpacing = ImVec2(4.0f, 4.0f);

	ImGuiIO& io = ImGui::GetIO();
	io.FontGlobalScale = 1.5;
}
