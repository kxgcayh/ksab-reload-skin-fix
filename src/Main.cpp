// KSAB Reload Skin Fix
//
// Kagura Style Armor Break (KSAB) puts its under-body armour on a damaged actor and hides the outfit's own skin
// geometry (FaceGen-tint shapes: neck, arms, legs) while it is worn. The skin is shown again only when KSAB takes the
// under-body off. Before a save loads, KSAB forgets the under-body without showing that skin; when the loaded save
// keeps the same outfit 3D but has no under-body worn, the outfit's skin stays hidden: invisible neck, chest and arms,
// floating hands. This plugin shows that skin again after each load, for actors that wear nothing from KSAB.esp.
//
// Based on ShowOutfitSkinFragments in KSAB 1.2.0 (GPL-3.0, Nexus 200454), which this plugin is licensed under too.

#include "PCH.h"

#include <atomic>

namespace
{
	constexpr auto kKsabEsp = "KSAB.esp"sv;

	bool g_ksabLoaded = false;

	// Bumped on every load start; passes queued for an earlier load see a different value and do nothing.
	std::atomic<std::uint32_t> g_loadGeneration{ 0 };

	bool IsFromKsab(const RE::TESForm* a_form)
	{
		const auto file = a_form ? a_form->GetFile(0) : nullptr;
		return file && file->GetFilename() == kKsabEsp;
	}

	// Shows the outfit skin KSAB left hidden. Returns the number of shapes shown, or -1 when the actor wears a KSAB
	// item (KSAB is managing that actor, so its hidden skin is intended).
	int ShowOutfitSkin(RE::Actor* a_actor)
	{
		const auto& biped = a_actor->GetBiped(false);
		if (!biped) {
			return 0;
		}
		for (std::uint32_t i = 0; i < RE::BIPED_OBJECTS::kEditorTotal; ++i) {
			if (IsFromKsab(biped->objects[i].item)) {
				return -1;
			}
		}

		const auto skin = a_actor->GetSkin();
		int        shown = 0;
		for (std::uint32_t i = 0; i < RE::BIPED_OBJECTS::kEditorTotal; ++i) {
			auto& obj = biped->objects[i];
			if (!obj.item || !obj.partClone || obj.item == skin || obj.item->GetFormType() != RE::FormType::Armor) {
				continue;
			}
			// a whole piece hidden is a torn-off item: KSAB's own after-load pass decides about it
			if (obj.partClone->GetAppCulled()) {
				continue;
			}
			RE::BSVisit::TraverseScenegraphGeometries(obj.partClone.get(), [&](RE::BSGeometry* a_geo) {
				auto prop = a_geo->GetGeometryRuntimeData().shaderProperty.get();
				auto lsp = prop ? netimmerse_cast<RE::BSLightingShaderProperty*>(prop) : nullptr;
				if (lsp && lsp->material && lsp->material->GetFeature() == RE::BSShaderMaterial::Feature::kFaceGenRGBTint &&
					a_geo->GetAppCulled()) {
					a_geo->SetAppCulled(false);
					++shown;
					logger::info("{:08X}: showed outfit skin '{}' of {:08X}", a_actor->GetFormID(),
						a_geo->name.c_str() ? a_geo->name.c_str() : "", obj.item->GetFormID());
				}
				return RE::BSVisit::BSVisitControl::kContinue;
			});
		}
		return shown;
	}

	void Pass(int a_index)
	{
		std::vector<RE::Actor*> actors;
		if (auto player = RE::PlayerCharacter::GetSingleton()) {
			actors.push_back(player);
		}
		if (auto lists = RE::ProcessLists::GetSingleton()) {
			for (auto& handle : lists->highActorHandles) {
				if (auto actor = handle.get(); actor) {
					actors.push_back(actor.get());
				}
			}
		}

		int total = 0;
		int managed = 0;
		for (auto actor : actors) {
			const int n = ShowOutfitSkin(actor);
			if (n < 0) {
				++managed;
			} else {
				total += n;
			}
		}
		logger::info("pass {}: {} actor(s), {} wearing a KSAB item (left alone), {} skin shape(s) shown", a_index,
			actors.size(), managed, total);
	}

	void MessageHandler(SKSE::MessagingInterface::Message* a_msg)
	{
		switch (a_msg->type) {
		case SKSE::MessagingInterface::kDataLoaded:
			{
				auto dh = RE::TESDataHandler::GetSingleton();
				g_ksabLoaded = dh && dh->LookupModByName(kKsabEsp);
				logger::info("KSAB.esp {}", g_ksabLoaded ? "loaded: active" : "not loaded: nothing to do");
			}
			break;
		case SKSE::MessagingInterface::kPreLoadGame:
		case SKSE::MessagingInterface::kNewGame:
			++g_loadGeneration;
			break;
		case SKSE::MessagingInterface::kPostLoadGame:
			if (g_ksabLoaded && a_msg->data) {
				const auto generation = ++g_loadGeneration;
				// after KSAB's own after-load passes (1.5 s to 6 s), while the 3D settles
				std::thread([generation] {
					int index = 1;
					for (auto delay : { 2s, 3s, 4s }) {
						std::this_thread::sleep_for(delay);
						if (g_loadGeneration != generation) {
							return;
						}
						SKSE::GetTaskInterface()->AddTask([index, generation] {
							if (g_loadGeneration == generation) {
								Pass(index);
							} else {
								logger::info("pass {}: skipped, another load started", index);
							}
						});
						++index;
					}
				}).detach();
			}
			break;
		default:
			break;
		}
	}
}

SKSEPluginLoad(const SKSE::LoadInterface* a_skse)
{
	SKSE::Init(a_skse, { .logRotate = 5 });
	logger::info("KSABReloadSkinFix {} on Skyrim {}", "1.0.0", REL::Module::get().version().string());

	if (!SKSE::GetMessagingInterface()->RegisterListener(MessageHandler)) {
		logger::error("failed to register messaging listener");
		return false;
	}
	return true;
}
