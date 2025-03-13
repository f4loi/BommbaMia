# almond_studio_abp24
[ABPCE24] Proyecto de Videojuegos del grupo Almond Studio de ABP 2024/25
Rama develop

```
almond_studio_abp24
├─ CMakeLists.txt
├─ LICENSE
├─ README.md
├─ README_V1.md
├─ assets
│  ├─ almondLogo.png
│  ├─ dos.png
│  ├─ fondomenu.png
│  ├─ gameOver.png
│  ├─ logoJuego.png
│  ├─ logoMenu.png
│  ├─ sonidos
│  │  ├─ Assets
│  │  │  ├─ Externos
│  │  │  ├─ Grabados
│  │  │  ├─ Musica
│  │  │  └─ Sintetizados
│  │  ├─ Build
│  │  │  └─ Desktop
│  │  │     ├─ EscenaGameOver.bank
│  │  │     ├─ EscenaGameplay.bank
│  │  │     ├─ EscenaMenu.bank
│  │  │     ├─ EscenaWin.bank
│  │  │     ├─ Master.bank
│  │  │     └─ Master.strings.bank
│  │  └─ Metadata
│  │     ├─ Asset
│  │     │  ├─ {0081cce3-c8a1-473e-9ce8-0499efe8869e}.xml
│  │     │  ├─ {49cce349-6e6e-4082-90cf-d6ce1f325b85}.xml
│  │     │  ├─ {ae92a0ad-843f-4660-83ef-57c07ffa1f16}.xml
│  │     │  ├─ {c1c3c78a-bcbc-4e9f-91d0-e694a420645e}.xml
│  │     │  └─ {fa762d49-6b4c-4c04-9f12-aeb670b6759f}.xml
│  │     ├─ AudioFile
│  │     │  ├─ {00093599-2414-452f-a3e2-f936d1da1183}.xml
│  │     │  ├─ {03859040-bc1c-4fc5-8d46-0a9730beb89d}.xml
│  │     │  ├─ {0c90619d-5c39-4af0-9e80-5a78e318ca3b}.xml
│  │     │  ├─ {0d14629b-5948-486d-a7b8-f19982264ab7}.xml
│  │     │  ├─ {0dcf3e57-e607-4882-bc6d-04326cc24469}.xml
│  │     │  ├─ {0dd84241-d42e-4f02-9f73-a91f1a3ef6e2}.xml
│  │     │  ├─ {0e34c13a-5635-48e4-beaf-1c57d0d9160f}.xml
│  │     │  ├─ {1161e748-4164-4f23-98b3-02ab056c0023}.xml
│  │     │  ├─ {116b8bf0-4dae-4ce7-9ccf-3c5ecaca2c15}.xml
│  │     │  ├─ {121a1257-5a8e-4397-aa77-659c907c33d3}.xml
│  │     │  ├─ {16589dbe-b76a-49f3-b7a9-22a3f637065c}.xml
│  │     │  ├─ {23c78720-427a-43d1-b900-f3eeb70bc8b6}.xml
│  │     │  ├─ {26f59bb3-9da9-4980-95b6-8041cf1bf09c}.xml
│  │     │  ├─ {286d71bf-f790-48c6-b979-3389eefa189a}.xml
│  │     │  ├─ {2ef525aa-5cb0-43f5-b4e1-84c20bea50e0}.xml
│  │     │  ├─ {307bec9d-02c6-44ae-9289-4174b9451564}.xml
│  │     │  ├─ {334644f3-150e-479a-9248-3a2e35b0a18e}.xml
│  │     │  ├─ {37fc0e32-85b8-4233-9b95-c00d2acb7b2d}.xml
│  │     │  ├─ {399110da-9ae8-4337-b2a6-75708064cc20}.xml
│  │     │  ├─ {3ce85aac-3457-4887-b46a-815f0e282026}.xml
│  │     │  ├─ {3e0d1876-c3f8-4067-a827-93d6b8f2d974}.xml
│  │     │  ├─ {41e30599-8ae8-4816-bfbc-ae3f222e374e}.xml
│  │     │  ├─ {429d4c23-1454-4ff2-bbeb-8f69bbe9bf72}.xml
│  │     │  ├─ {476e44ca-3c93-4989-a75a-f8947d872e4c}.xml
│  │     │  ├─ {4e8e7267-c967-4ae9-8489-c94ed61c23d0}.xml
│  │     │  ├─ {549a3859-916d-4cff-93eb-f0e7f4549a5c}.xml
│  │     │  ├─ {5575b755-ce5e-4ce4-bf6b-63fd5b748c29}.xml
│  │     │  ├─ {55cbdd22-cd3c-4105-9ffe-6a49e654f655}.xml
│  │     │  ├─ {5888ad7b-1a73-444d-bc3d-0539e5a879eb}.xml
│  │     │  ├─ {5bca3585-a035-4804-b89f-02f45b012f90}.xml
│  │     │  ├─ {5bd25c47-345b-4db4-a204-44ff4288e4c9}.xml
│  │     │  ├─ {5c87474b-6ee7-4fa3-80c2-915f54b2f5e9}.xml
│  │     │  ├─ {67cab5fd-6628-432a-90fb-8d88d36d4b58}.xml
│  │     │  ├─ {7139a078-ca70-4123-9c1a-b07a4b94de02}.xml
│  │     │  ├─ {72ef4d97-85fb-481b-b520-4ad40c49dc42}.xml
│  │     │  ├─ {75adad9f-d97e-4e37-bfc1-9944a533e566}.xml
│  │     │  ├─ {77ebdaaa-8aba-495a-b565-6d85a361f5f0}.xml
│  │     │  ├─ {7ac1fca5-e27f-448e-8622-c5def33ed179}.xml
│  │     │  ├─ {83334add-6e5d-4641-bc54-fc4710a55a1b}.xml
│  │     │  ├─ {85a84d15-1a72-4f13-8f6a-4b6279e8f975}.xml
│  │     │  ├─ {884b3801-bcc2-42a3-a993-b8fc9efa8c23}.xml
│  │     │  ├─ {886bb237-0ebf-492c-9408-817b32943c2c}.xml
│  │     │  ├─ {8891d346-495c-4c7e-a4c2-d15f9b0a511a}.xml
│  │     │  ├─ {8ad55e93-e7e2-4955-9853-9586569417b4}.xml
│  │     │  ├─ {913b9cab-7c54-478c-aa4a-683b398affc2}.xml
│  │     │  ├─ {92b2ab67-7c76-4651-94c5-d6a20737fcd5}.xml
│  │     │  ├─ {97698a33-4374-4e0e-b0cd-a1de6494a95e}.xml
│  │     │  ├─ {9819dfc5-6a3c-45b0-a2da-5cc1a7d42c65}.xml
│  │     │  ├─ {99f9e6ca-184f-4d38-80cf-f382e0e1f4d3}.xml
│  │     │  ├─ {9f144a92-a739-4966-9f47-9d9e3d3a636b}.xml
│  │     │  ├─ {a8d3cfd7-e1e5-4930-994d-3c769a7f22e6}.xml
│  │     │  ├─ {a9e96299-0901-47a9-a34e-ecab02bfb72b}.xml
│  │     │  ├─ {ad91affb-3953-4196-aab0-419cdfd9c08a}.xml
│  │     │  ├─ {ae9f967f-f363-4a7a-a3bc-bc0caac018cf}.xml
│  │     │  ├─ {b1c6888c-1498-40f7-b7b5-f7ff6d22603b}.xml
│  │     │  ├─ {b5096996-51d7-45d0-84f9-3a364b6b421e}.xml
│  │     │  ├─ {b52a3776-af20-4d17-bf93-699249805642}.xml
│  │     │  ├─ {b7257a37-4fe6-494a-90d9-44f66a68adb7}.xml
│  │     │  ├─ {c2b01739-80bd-433c-b718-71dad43a11fb}.xml
│  │     │  ├─ {c5ce7bcc-77b0-4709-a446-a646dcf1bf23}.xml
│  │     │  ├─ {ca2e4116-6bc3-4a5b-9e24-8365fae27cc3}.xml
│  │     │  ├─ {cf862705-0625-4b29-8edd-5acc0d6e467f}.xml
│  │     │  ├─ {d9fbb811-a1d7-4883-ab8c-82e135e3aed1}.xml
│  │     │  ├─ {da7e9b63-2a24-4840-a38c-04b6811789e1}.xml
│  │     │  ├─ {dd298e58-4830-4a26-bb9a-412b2e1d9e94}.xml
│  │     │  ├─ {e06133ec-ab3c-47a6-8534-783080fd8026}.xml
│  │     │  ├─ {e1bacefb-35fc-4f87-b15d-bf07e7d43e6f}.xml
│  │     │  ├─ {e432d3b7-0be1-4d2b-9cdc-cd8b155676f8}.xml
│  │     │  ├─ {e51cb0c2-554a-4efa-9d23-a1bb77c9190a}.xml
│  │     │  ├─ {e6814efd-f220-4053-a168-688e62eb270d}.xml
│  │     │  ├─ {e93845ff-f482-4d39-81c6-fc7b94f07627}.xml
│  │     │  ├─ {e9d4d5bd-5d43-41ec-a406-b56ad6cd933a}.xml
│  │     │  ├─ {ef9708f6-6ef6-4cfe-9058-ae3ec2dd3861}.xml
│  │     │  ├─ {efaefea8-8a85-46d9-a6cf-4f44070b371f}.xml
│  │     │  ├─ {f22c441a-fdeb-4370-a527-284c019868ee}.xml
│  │     │  ├─ {f2c5af79-e471-4e89-8f8c-3edb8a915c1d}.xml
│  │     │  └─ {f6cea1c6-4ed9-45f4-ad3a-9acfcb148080}.xml
│  │     ├─ Bank
│  │     │  ├─ {4d6f58cd-b42f-4981-8e7f-23cc13301665}.xml
│  │     │  ├─ {59e735b4-6c6e-4a05-ba67-630d581f3ff1}.xml
│  │     │  ├─ {bfe9343e-36f3-4820-b21d-188c9c82cae8}.xml
│  │     │  ├─ {c58d356d-ee19-4492-8d51-cade97b226af}.xml
│  │     │  └─ {f4f91f07-021a-4567-b182-06f4ef755653}.xml
│  │     ├─ BankFolder
│  │     │  └─ {04a44975-c17e-4f67-b899-129c0c4553f2}.xml
│  │     ├─ EffectPreset
│  │     │  └─ {356606cb-7893-4cc4-baff-65b95ccd0bf0}.xml
│  │     ├─ EffectPresetFolder
│  │     │  └─ {cc7dc51f-9bcd-4f20-ae6d-93c38454b09f}.xml
│  │     ├─ EncodingSetting
│  │     │  └─ {fae673ae-013e-4537-9a5e-b75460cc5f27}.xml
│  │     ├─ Event
│  │     │  ├─ {026eac47-45ad-4bd6-acc1-81481c7b64b0}.xml
│  │     │  ├─ {079def9a-d646-4140-a89d-5dc7ae28f20b}.xml
│  │     │  ├─ {09c7c092-5f9a-4ab1-bc88-6c38667fdd04}.xml
│  │     │  ├─ {11d701e3-7f82-4532-9904-cd52efadd1b0}.xml
│  │     │  ├─ {2a67fa4f-3997-49cc-9ffa-6b7ceef8e576}.xml
│  │     │  ├─ {5c580940-9478-484e-9fdd-8a119925cf64}.xml
│  │     │  ├─ {6631999f-f7e7-454b-b3a3-a7f17486876c}.xml
│  │     │  ├─ {691ecd48-064b-49da-b36e-56a0ef76e0b9}.xml
│  │     │  ├─ {6edea2f0-7371-47ba-8336-90c65a7eae7b}.xml
│  │     │  ├─ {7c2a5858-0bb0-430a-a187-35b5af327797}.xml
│  │     │  ├─ {7e06e276-91f5-42b7-a4da-9c03f75ebc45}.xml
│  │     │  ├─ {9166e8b0-edf1-4d91-8409-c5e131232543}.xml
│  │     │  ├─ {9ff6718b-775b-4b09-adb3-b9236242909b}.xml
│  │     │  ├─ {a65b224d-d2a4-4021-a12c-585afbc90fa1}.xml
│  │     │  ├─ {b098d9e6-9425-4ede-a973-b193eea76bed}.xml
│  │     │  ├─ {b4590ffd-250a-4b5c-824f-a6ff22dd3bd8}.xml
│  │     │  ├─ {c46882a0-6256-4673-8a8d-fa9a7ab4b25d}.xml
│  │     │  ├─ {c7c1f1c5-4616-413e-b97b-52a04988028d}.xml
│  │     │  ├─ {d9001538-0583-4c85-bd56-05b6da51c2d8}.xml
│  │     │  ├─ {db92c895-f937-462e-a7da-d82b8aabe759}.xml
│  │     │  ├─ {e801fe19-3844-472f-857a-05e76521e473}.xml
│  │     │  ├─ {f6cb113c-2ef0-4829-abe1-b523933417d6}.xml
│  │     │  └─ {ff0e2684-dcb6-46f2-b713-7739d53f02b1}.xml
│  │     ├─ EventFolder
│  │     │  ├─ {023d0b41-b33e-45b3-b4e4-80c8181833f3}.xml
│  │     │  ├─ {08b23473-eb40-4c0f-aa84-ffede5170501}.xml
│  │     │  ├─ {0e641a5a-19fc-417f-a262-5948877cda41}.xml
│  │     │  ├─ {a8a9db79-9751-4950-9dd4-49f379080d64}.xml
│  │     │  ├─ {c3938fb0-1ccb-4272-b390-63497afd2fb4}.xml
│  │     │  ├─ {ca634ca9-1516-40a0-b5e7-0105b3721bc4}.xml
│  │     │  └─ {f12817d1-ebc9-4f32-8d98-3638f6a0a519}.xml
│  │     ├─ Master.xml
│  │     ├─ Mixer.xml
│  │     ├─ ParameterPresetFolder
│  │     │  └─ {74f425db-0ed5-40ec-90f5-025b5aabe117}.xml
│  │     ├─ Platform
│  │     │  └─ {4cc3a787-90d1-4765-8605-faac3e4f2c5a}.xml
│  │     ├─ ProfilerFolder
│  │     │  └─ {9cefa116-310d-4d1c-b510-c8256858344f}.xml
│  │     ├─ Return
│  │     │  └─ {f1d3ed53-df69-4bdf-9f41-c0ff56f5ac9f}.xml
│  │     ├─ SandboxFolder
│  │     │  └─ {97205e39-6bf3-40f1-88e6-941275cee1a2}.xml
│  │     ├─ SnapshotGroup
│  │     │  └─ {2daf652a-4b4b-43d0-902f-ee7e897b8b2d}.xml
│  │     ├─ Tags.xml
│  │     └─ Workspace.xml
│  ├─ tres.png
│  └─ uno.png
├─ fmod
│  ├─ api
│  │  ├─ core
│  │  │  ├─ examples
│  │  │  │  ├─ 3d
│  │  │  │  │  ├─ 3d.cflags
│  │  │  │  │  ├─ 3d.config
│  │  │  │  │  ├─ 3d.creator
│  │  │  │  │  ├─ 3d.creator.shared
│  │  │  │  │  ├─ 3d.cxxflags
│  │  │  │  │  ├─ 3d.files
│  │  │  │  │  └─ 3d.includes
│  │  │  │  ├─ 3d.cpp
│  │  │  │  ├─ asyncio
│  │  │  │  │  ├─ asyncio.cflags
│  │  │  │  │  ├─ asyncio.config
│  │  │  │  │  ├─ asyncio.creator
│  │  │  │  │  ├─ asyncio.creator.shared
│  │  │  │  │  ├─ asyncio.cxxflags
│  │  │  │  │  ├─ asyncio.files
│  │  │  │  │  └─ asyncio.includes
│  │  │  │  ├─ asyncio.cpp
│  │  │  │  ├─ channel_groups
│  │  │  │  │  ├─ channel_groups.cflags
│  │  │  │  │  ├─ channel_groups.config
│  │  │  │  │  ├─ channel_groups.creator
│  │  │  │  │  ├─ channel_groups.creator.shared
│  │  │  │  │  ├─ channel_groups.cxxflags
│  │  │  │  │  ├─ channel_groups.files
│  │  │  │  │  └─ channel_groups.includes
│  │  │  │  ├─ channel_groups.cpp
│  │  │  │  ├─ common.cpp
│  │  │  │  ├─ common.h
│  │  │  │  ├─ common_platform.cpp
│  │  │  │  ├─ common_platform.h
│  │  │  │  ├─ convolution_reverb
│  │  │  │  │  ├─ convolution_reverb.cflags
│  │  │  │  │  ├─ convolution_reverb.config
│  │  │  │  │  ├─ convolution_reverb.creator
│  │  │  │  │  ├─ convolution_reverb.creator.shared
│  │  │  │  │  ├─ convolution_reverb.cxxflags
│  │  │  │  │  ├─ convolution_reverb.files
│  │  │  │  │  └─ convolution_reverb.includes
│  │  │  │  ├─ convolution_reverb.cpp
│  │  │  │  ├─ dsp_custom
│  │  │  │  │  ├─ dsp_custom.cflags
│  │  │  │  │  ├─ dsp_custom.config
│  │  │  │  │  ├─ dsp_custom.creator
│  │  │  │  │  ├─ dsp_custom.creator.shared
│  │  │  │  │  ├─ dsp_custom.cxxflags
│  │  │  │  │  ├─ dsp_custom.files
│  │  │  │  │  └─ dsp_custom.includes
│  │  │  │  ├─ dsp_custom.cpp
│  │  │  │  ├─ dsp_effect_per_speaker
│  │  │  │  │  ├─ dsp_effect_per_speaker.cflags
│  │  │  │  │  ├─ dsp_effect_per_speaker.config
│  │  │  │  │  ├─ dsp_effect_per_speaker.creator
│  │  │  │  │  ├─ dsp_effect_per_speaker.creator.shared
│  │  │  │  │  ├─ dsp_effect_per_speaker.cxxflags
│  │  │  │  │  ├─ dsp_effect_per_speaker.files
│  │  │  │  │  └─ dsp_effect_per_speaker.includes
│  │  │  │  ├─ dsp_effect_per_speaker.cpp
│  │  │  │  ├─ dsp_inspector
│  │  │  │  │  ├─ dsp_inspector.cflags
│  │  │  │  │  ├─ dsp_inspector.config
│  │  │  │  │  ├─ dsp_inspector.creator
│  │  │  │  │  ├─ dsp_inspector.creator.shared
│  │  │  │  │  ├─ dsp_inspector.cxxflags
│  │  │  │  │  ├─ dsp_inspector.files
│  │  │  │  │  └─ dsp_inspector.includes
│  │  │  │  ├─ dsp_inspector.cpp
│  │  │  │  ├─ effects
│  │  │  │  │  ├─ effects.cflags
│  │  │  │  │  ├─ effects.config
│  │  │  │  │  ├─ effects.creator
│  │  │  │  │  ├─ effects.creator.shared
│  │  │  │  │  ├─ effects.cxxflags
│  │  │  │  │  ├─ effects.files
│  │  │  │  │  └─ effects.includes
│  │  │  │  ├─ effects.cpp
│  │  │  │  ├─ gapless_playback
│  │  │  │  │  ├─ gapless_playback.cflags
│  │  │  │  │  ├─ gapless_playback.config
│  │  │  │  │  ├─ gapless_playback.creator
│  │  │  │  │  ├─ gapless_playback.creator.shared
│  │  │  │  │  ├─ gapless_playback.cxxflags
│  │  │  │  │  ├─ gapless_playback.files
│  │  │  │  │  └─ gapless_playback.includes
│  │  │  │  ├─ gapless_playback.cpp
│  │  │  │  ├─ generate_tone
│  │  │  │  │  ├─ generate_tone.cflags
│  │  │  │  │  ├─ generate_tone.config
│  │  │  │  │  ├─ generate_tone.creator
│  │  │  │  │  ├─ generate_tone.creator.shared
│  │  │  │  │  ├─ generate_tone.cxxflags
│  │  │  │  │  ├─ generate_tone.files
│  │  │  │  │  └─ generate_tone.includes
│  │  │  │  ├─ generate_tone.cpp
│  │  │  │  ├─ granular_synth
│  │  │  │  │  ├─ granular_synth.cflags
│  │  │  │  │  ├─ granular_synth.config
│  │  │  │  │  ├─ granular_synth.creator
│  │  │  │  │  ├─ granular_synth.creator.shared
│  │  │  │  │  ├─ granular_synth.cxxflags
│  │  │  │  │  ├─ granular_synth.files
│  │  │  │  │  └─ granular_synth.includes
│  │  │  │  ├─ granular_synth.cpp
│  │  │  │  ├─ load_from_memory
│  │  │  │  │  ├─ load_from_memory.cflags
│  │  │  │  │  ├─ load_from_memory.config
│  │  │  │  │  ├─ load_from_memory.creator
│  │  │  │  │  ├─ load_from_memory.creator.shared
│  │  │  │  │  ├─ load_from_memory.cxxflags
│  │  │  │  │  ├─ load_from_memory.files
│  │  │  │  │  └─ load_from_memory.includes
│  │  │  │  ├─ load_from_memory.cpp
│  │  │  │  ├─ make
│  │  │  │  │  ├─ 3d.makefile
│  │  │  │  │  ├─ asyncio.makefile
│  │  │  │  │  ├─ channel_groups.makefile
│  │  │  │  │  ├─ convolution_reverb.makefile
│  │  │  │  │  ├─ dsp_custom.makefile
│  │  │  │  │  ├─ dsp_effect_per_speaker.makefile
│  │  │  │  │  ├─ dsp_inspector.makefile
│  │  │  │  │  ├─ effects.makefile
│  │  │  │  │  ├─ gapless_playback.makefile
│  │  │  │  │  ├─ generate_tone.makefile
│  │  │  │  │  ├─ granular_synth.makefile
│  │  │  │  │  ├─ load_from_memory.makefile
│  │  │  │  │  ├─ multiple_speaker.makefile
│  │  │  │  │  ├─ multiple_system.makefile
│  │  │  │  │  ├─ net_stream.makefile
│  │  │  │  │  ├─ play_sound.makefile
│  │  │  │  │  ├─ play_stream.makefile
│  │  │  │  │  ├─ record.makefile
│  │  │  │  │  ├─ record_enumeration.makefile
│  │  │  │  │  └─ user_created_sound.makefile
│  │  │  │  ├─ media
│  │  │  │  │  ├─ drumloop.wav
│  │  │  │  │  ├─ granular
│  │  │  │  │  │  ├─ truck_idle_off_01.wav
│  │  │  │  │  │  ├─ truck_idle_off_02.wav
│  │  │  │  │  │  ├─ truck_idle_off_03.wav
│  │  │  │  │  │  ├─ truck_idle_off_04.wav
│  │  │  │  │  │  ├─ truck_idle_off_05.wav
│  │  │  │  │  │  └─ truck_idle_off_06.wav
│  │  │  │  │  ├─ jaguar.wav
│  │  │  │  │  ├─ singing.wav
│  │  │  │  │  ├─ standrews.wav
│  │  │  │  │  ├─ swish.wav
│  │  │  │  │  ├─ wave.mp3
│  │  │  │  │  └─ wave_vorbis.fsb
│  │  │  │  ├─ multiple_speaker
│  │  │  │  │  ├─ multiple_speaker.cflags
│  │  │  │  │  ├─ multiple_speaker.config
│  │  │  │  │  ├─ multiple_speaker.creator
│  │  │  │  │  ├─ multiple_speaker.creator.shared
│  │  │  │  │  ├─ multiple_speaker.cxxflags
│  │  │  │  │  ├─ multiple_speaker.files
│  │  │  │  │  └─ multiple_speaker.includes
│  │  │  │  ├─ multiple_speaker.cpp
│  │  │  │  ├─ multiple_system
│  │  │  │  │  ├─ multiple_system.cflags
│  │  │  │  │  ├─ multiple_system.config
│  │  │  │  │  ├─ multiple_system.creator
│  │  │  │  │  ├─ multiple_system.creator.shared
│  │  │  │  │  ├─ multiple_system.cxxflags
│  │  │  │  │  ├─ multiple_system.files
│  │  │  │  │  └─ multiple_system.includes
│  │  │  │  ├─ multiple_system.cpp
│  │  │  │  ├─ net_stream
│  │  │  │  │  ├─ net_stream.cflags
│  │  │  │  │  ├─ net_stream.config
│  │  │  │  │  ├─ net_stream.creator
│  │  │  │  │  ├─ net_stream.creator.shared
│  │  │  │  │  ├─ net_stream.cxxflags
│  │  │  │  │  ├─ net_stream.files
│  │  │  │  │  └─ net_stream.includes
│  │  │  │  ├─ net_stream.cpp
│  │  │  │  ├─ play_sound
│  │  │  │  │  ├─ play_sound.cflags
│  │  │  │  │  ├─ play_sound.config
│  │  │  │  │  ├─ play_sound.creator
│  │  │  │  │  ├─ play_sound.creator.shared
│  │  │  │  │  ├─ play_sound.cxxflags
│  │  │  │  │  ├─ play_sound.files
│  │  │  │  │  └─ play_sound.includes
│  │  │  │  ├─ play_sound.cpp
│  │  │  │  ├─ play_stream
│  │  │  │  │  ├─ play_stream.cflags
│  │  │  │  │  ├─ play_stream.config
│  │  │  │  │  ├─ play_stream.creator
│  │  │  │  │  ├─ play_stream.creator.shared
│  │  │  │  │  ├─ play_stream.cxxflags
│  │  │  │  │  ├─ play_stream.files
│  │  │  │  │  └─ play_stream.includes
│  │  │  │  ├─ play_stream.cpp
│  │  │  │  ├─ plugins
│  │  │  │  │  ├─ fmod_codec_raw.cpp
│  │  │  │  │  ├─ fmod_distance_filter.cpp
│  │  │  │  │  ├─ fmod_gain.cpp
│  │  │  │  │  ├─ fmod_noise.cpp
│  │  │  │  │  └─ fmod_rnbo.cpp
│  │  │  │  ├─ record
│  │  │  │  │  ├─ record.cflags
│  │  │  │  │  ├─ record.config
│  │  │  │  │  ├─ record.creator
│  │  │  │  │  ├─ record.creator.shared
│  │  │  │  │  ├─ record.cxxflags
│  │  │  │  │  ├─ record.files
│  │  │  │  │  └─ record.includes
│  │  │  │  ├─ record.cpp
│  │  │  │  ├─ record_enumeration
│  │  │  │  │  ├─ record_enumeration.cflags
│  │  │  │  │  ├─ record_enumeration.config
│  │  │  │  │  ├─ record_enumeration.creator
│  │  │  │  │  ├─ record_enumeration.creator.shared
│  │  │  │  │  ├─ record_enumeration.cxxflags
│  │  │  │  │  ├─ record_enumeration.files
│  │  │  │  │  └─ record_enumeration.includes
│  │  │  │  ├─ record_enumeration.cpp
│  │  │  │  ├─ user_created_sound
│  │  │  │  │  ├─ user_created_sound.cflags
│  │  │  │  │  ├─ user_created_sound.config
│  │  │  │  │  ├─ user_created_sound.creator
│  │  │  │  │  ├─ user_created_sound.creator.shared
│  │  │  │  │  ├─ user_created_sound.cxxflags
│  │  │  │  │  ├─ user_created_sound.files
│  │  │  │  │  └─ user_created_sound.includes
│  │  │  │  └─ user_created_sound.cpp
│  │  │  ├─ inc
│  │  │  │  ├─ fmod.cs
│  │  │  │  ├─ fmod.h
│  │  │  │  ├─ fmod.hpp
│  │  │  │  ├─ fmod_codec.h
│  │  │  │  ├─ fmod_common.h
│  │  │  │  ├─ fmod_dsp.cs
│  │  │  │  ├─ fmod_dsp.h
│  │  │  │  ├─ fmod_dsp_effects.h
│  │  │  │  ├─ fmod_errors.cs
│  │  │  │  ├─ fmod_errors.h
│  │  │  │  └─ fmod_output.h
│  │  │  └─ lib
│  │  │     ├─ arm
│  │  │     │  ├─ libfmod.so
│  │  │     │  ├─ libfmod.so.13
│  │  │     │  ├─ libfmod.so.13.26
│  │  │     │  ├─ libfmodL.so
│  │  │     │  ├─ libfmodL.so.13
│  │  │     │  └─ libfmodL.so.13.26
│  │  │     ├─ arm64
│  │  │     │  ├─ libfmod.so
│  │  │     │  ├─ libfmod.so.13
│  │  │     │  ├─ libfmod.so.13.26
│  │  │     │  ├─ libfmodL.so
│  │  │     │  ├─ libfmodL.so.13
│  │  │     │  └─ libfmodL.so.13.26
│  │  │     ├─ x86
│  │  │     │  ├─ libfmod.so
│  │  │     │  ├─ libfmod.so.13
│  │  │     │  ├─ libfmod.so.13.26
│  │  │     │  ├─ libfmodL.so
│  │  │     │  ├─ libfmodL.so.13
│  │  │     │  └─ libfmodL.so.13.26
│  │  │     └─ x86_64
│  │  │        ├─ libfmod.so
│  │  │        ├─ libfmod.so.13
│  │  │        ├─ libfmod.so.13.26
│  │  │        ├─ libfmodL.so
│  │  │        ├─ libfmodL.so.13
│  │  │        └─ libfmodL.so.13.26
│  │  ├─ fsbank
│  │  │  ├─ inc
│  │  │  │  ├─ fsbank.h
│  │  │  │  └─ fsbank_errors.h
│  │  │  └─ lib
│  │  │     ├─ x86
│  │  │     │  ├─ libfsbank.so
│  │  │     │  ├─ libfsbank.so.13
│  │  │     │  ├─ libfsbank.so.13.26
│  │  │     │  ├─ libfsbankL.so
│  │  │     │  ├─ libfsbankL.so.13
│  │  │     │  ├─ libfsbankL.so.13.26
│  │  │     │  ├─ libfsbvorbis.so
│  │  │     │  └─ libopus.so
│  │  │     └─ x86_64
│  │  │        ├─ libfsbank.so
│  │  │        ├─ libfsbank.so.13
│  │  │        ├─ libfsbank.so.13.26
│  │  │        ├─ libfsbankL.so
│  │  │        ├─ libfsbankL.so.13
│  │  │        ├─ libfsbankL.so.13.26
│  │  │        ├─ libfsbvorbis.so
│  │  │        └─ libopus.so
│  │  └─ studio
│  │     ├─ examples
│  │     │  ├─ 3d
│  │     │  │  ├─ 3d.cflags
│  │     │  │  ├─ 3d.config
│  │     │  │  ├─ 3d.creator
│  │     │  │  ├─ 3d.creator.shared
│  │     │  │  ├─ 3d.cxxflags
│  │     │  │  ├─ 3d.files
│  │     │  │  └─ 3d.includes
│  │     │  ├─ 3d.cpp
│  │     │  ├─ 3d_multi
│  │     │  │  ├─ 3d_multi.cflags
│  │     │  │  ├─ 3d_multi.config
│  │     │  │  ├─ 3d_multi.creator
│  │     │  │  ├─ 3d_multi.creator.shared
│  │     │  │  ├─ 3d_multi.cxxflags
│  │     │  │  ├─ 3d_multi.files
│  │     │  │  └─ 3d_multi.includes
│  │     │  ├─ 3d_multi.cpp
│  │     │  ├─ common.cpp
│  │     │  ├─ common.h
│  │     │  ├─ common_platform.cpp
│  │     │  ├─ common_platform.h
│  │     │  ├─ event_parameter
│  │     │  │  ├─ event_parameter.cflags
│  │     │  │  ├─ event_parameter.config
│  │     │  │  ├─ event_parameter.creator
│  │     │  │  ├─ event_parameter.creator.shared
│  │     │  │  ├─ event_parameter.cxxflags
│  │     │  │  ├─ event_parameter.files
│  │     │  │  └─ event_parameter.includes
│  │     │  ├─ event_parameter.cpp
│  │     │  ├─ load_banks
│  │     │  │  ├─ load_banks.cflags
│  │     │  │  ├─ load_banks.config
│  │     │  │  ├─ load_banks.creator
│  │     │  │  ├─ load_banks.creator.shared
│  │     │  │  ├─ load_banks.cxxflags
│  │     │  │  ├─ load_banks.files
│  │     │  │  └─ load_banks.includes
│  │     │  ├─ load_banks.cpp
│  │     │  ├─ make
│  │     │  │  ├─ 3d.makefile
│  │     │  │  ├─ 3d_multi.makefile
│  │     │  │  ├─ event_parameter.makefile
│  │     │  │  ├─ load_banks.makefile
│  │     │  │  ├─ music_callbacks.makefile
│  │     │  │  ├─ objectpan.makefile
│  │     │  │  ├─ programmer_sound.makefile
│  │     │  │  ├─ recording_playback.makefile
│  │     │  │  └─ simple_event.makefile
│  │     │  ├─ media
│  │     │  │  ├─ Dialogue_CN.bank
│  │     │  │  ├─ Dialogue_EN.bank
│  │     │  │  ├─ Dialogue_JP.bank
│  │     │  │  ├─ Master.bank
│  │     │  │  ├─ Master.strings.bank
│  │     │  │  ├─ Music.bank
│  │     │  │  ├─ SFX.bank
│  │     │  │  ├─ VO.bank
│  │     │  │  ├─ Vehicles.bank
│  │     │  │  └─ programmer_sound.fsb
│  │     │  ├─ music_callbacks
│  │     │  │  ├─ music_callbacks.cflags
│  │     │  │  ├─ music_callbacks.config
│  │     │  │  ├─ music_callbacks.creator
│  │     │  │  ├─ music_callbacks.creator.shared
│  │     │  │  ├─ music_callbacks.cxxflags
│  │     │  │  ├─ music_callbacks.files
│  │     │  │  └─ music_callbacks.includes
│  │     │  ├─ music_callbacks.cpp
│  │     │  ├─ objectpan
│  │     │  │  ├─ objectpan.cflags
│  │     │  │  ├─ objectpan.config
│  │     │  │  ├─ objectpan.creator
│  │     │  │  ├─ objectpan.creator.shared
│  │     │  │  ├─ objectpan.cxxflags
│  │     │  │  ├─ objectpan.files
│  │     │  │  └─ objectpan.includes
│  │     │  ├─ objectpan.cpp
│  │     │  ├─ programmer_sound
│  │     │  │  ├─ programmer_sound.cflags
│  │     │  │  ├─ programmer_sound.config
│  │     │  │  ├─ programmer_sound.creator
│  │     │  │  ├─ programmer_sound.creator.shared
│  │     │  │  ├─ programmer_sound.cxxflags
│  │     │  │  ├─ programmer_sound.files
│  │     │  │  └─ programmer_sound.includes
│  │     │  ├─ programmer_sound.cpp
│  │     │  ├─ recording_playback
│  │     │  │  ├─ recording_playback.cflags
│  │     │  │  ├─ recording_playback.config
│  │     │  │  ├─ recording_playback.creator
│  │     │  │  ├─ recording_playback.creator.shared
│  │     │  │  ├─ recording_playback.cxxflags
│  │     │  │  ├─ recording_playback.files
│  │     │  │  └─ recording_playback.includes
│  │     │  ├─ recording_playback.cpp
│  │     │  ├─ simple_event
│  │     │  │  ├─ simple_event.cflags
│  │     │  │  ├─ simple_event.config
│  │     │  │  ├─ simple_event.creator
│  │     │  │  ├─ simple_event.creator.shared
│  │     │  │  ├─ simple_event.cxxflags
│  │     │  │  ├─ simple_event.files
│  │     │  │  └─ simple_event.includes
│  │     │  └─ simple_event.cpp
│  │     ├─ inc
│  │     │  ├─ fmod_studio.cs
│  │     │  ├─ fmod_studio.h
│  │     │  ├─ fmod_studio.hpp
│  │     │  └─ fmod_studio_common.h
│  │     └─ lib
│  │        ├─ arm
│  │        │  ├─ libfmodstudio.so
│  │        │  ├─ libfmodstudio.so.13
│  │        │  ├─ libfmodstudio.so.13.26
│  │        │  ├─ libfmodstudioL.so
│  │        │  ├─ libfmodstudioL.so.13
│  │        │  └─ libfmodstudioL.so.13.26
│  │        ├─ arm64
│  │        │  ├─ libfmodstudio.so
│  │        │  ├─ libfmodstudio.so.13
│  │        │  ├─ libfmodstudio.so.13.26
│  │        │  ├─ libfmodstudioL.so
│  │        │  ├─ libfmodstudioL.so.13
│  │        │  └─ libfmodstudioL.so.13.26
│  │        ├─ x86
│  │        │  ├─ libfmodstudio.so
│  │        │  ├─ libfmodstudio.so.13
│  │        │  ├─ libfmodstudio.so.13.26
│  │        │  ├─ libfmodstudioL.so
│  │        │  ├─ libfmodstudioL.so.13
│  │        │  └─ libfmodstudioL.so.13.26
│  │        └─ x86_64
│  │           ├─ libfmodstudio.so
│  │           ├─ libfmodstudio.so.13
│  │           ├─ libfmodstudio.so.13.26
│  │           ├─ libfmodstudioL.so
│  │           ├─ libfmodstudioL.so.13
│  │           └─ libfmodstudioL.so.13.26
│  ├─ bin
│  │  ├─ Qt
│  │  │  └─ platforms
│  │  │     └─ libqxcb.so
│  │  ├─ fmodprofiler
│  │  ├─ fsbank
│  │  ├─ fsbank_gui
│  │  ├─ lib
│  │  │  ├─ libQt5Core.so.5
│  │  │  ├─ libQt5DBus.so.5
│  │  │  ├─ libQt5Gui.so.5
│  │  │  ├─ libQt5Network.so.5
│  │  │  ├─ libQt5Widgets.so.5
│  │  │  ├─ libQt5XcbQpa.so.5
│  │  │  ├─ libQt5Xml.so.5
│  │  │  ├─ libfmodL.so.13
│  │  │  ├─ libfsbankL.so.13
│  │  │  ├─ libfsbvorbis.so
│  │  │  ├─ libicudata.so.56
│  │  │  ├─ libicui18n.so.56
│  │  │  ├─ libicuuc.so.56
│  │  │  └─ libopus.so
│  │  └─ qt.conf
│  ├─ doc
│  │  ├─ FMOD API User Manual
│  │  │  ├─ core-api-channel.html
│  │  │  ├─ core-api-channelcontrol.html
│  │  │  ├─ core-api-channelgroup.html
│  │  │  ├─ core-api-common-dsp-effects.html
│  │  │  ├─ core-api-common.html
│  │  │  ├─ core-api-dsp.html
│  │  │  ├─ core-api-dspconnection.html
│  │  │  ├─ core-api-geometry.html
│  │  │  ├─ core-api-platform-android.html
│  │  │  ├─ core-api-platform-ios.html
│  │  │  ├─ core-api-reverb3d.html
│  │  │  ├─ core-api-sound.html
│  │  │  ├─ core-api-soundgroup.html
│  │  │  ├─ core-api-system.html
│  │  │  ├─ core-api.html
│  │  │  ├─ core-guide.html
│  │  │  ├─ effects-reference.html
│  │  │  ├─ fsbank-api.html
│  │  │  ├─ glossary.html
│  │  │  ├─ images
│  │  │  │  ├─ 3d-reverb.png
│  │  │  │  ├─ 3d-studio-1.png
│  │  │  │  ├─ 3d-studio-2.png
│  │  │  │  ├─ 3d-studio-3.png
│  │  │  │  ├─ dsp-chain.png
│  │  │  │  ├─ dsp-channelmix-grouping.svg
│  │  │  │  ├─ dsp-channelmix-levels.svg
│  │  │  │  ├─ dsp-channelmix-routing.svg
│  │  │  │  ├─ dsp-chorus-wave.svg
│  │  │  │  ├─ dsp-compressor.svg
│  │  │  │  ├─ dsp-convolution-impulse.svg
│  │  │  │  ├─ dsp-delay-wave.svg
│  │  │  │  ├─ dsp-distortion-wave.svg
│  │  │  │  ├─ dsp-echo-wave.svg
│  │  │  │  ├─ dsp-fft-blackman.png
│  │  │  │  ├─ dsp-fft-blackmanharris.png
│  │  │  │  ├─ dsp-fft-hamming.png
│  │  │  │  ├─ dsp-fft-hanning.png
│  │  │  │  ├─ dsp-fft-process.png
│  │  │  │  ├─ dsp-fft-process.svg
│  │  │  │  ├─ dsp-fft-rectangle.png
│  │  │  │  ├─ dsp-fft-triangle.png
│  │  │  │  ├─ dsp-flange-wave.svg
│  │  │  │  ├─ dsp-limiter-signals.svg
│  │  │  │  ├─ dsp-multibandeq-bands.svg
│  │  │  │  ├─ dsp-normalize-signals.svg
│  │  │  │  ├─ dsp-objectpanner-diagram.svg
│  │  │  │  ├─ dsp-oscillator-waves.svg
│  │  │  │  ├─ dsp-pan-2d-height-side.svg
│  │  │  │  ├─ dsp-pan-2d-height.svg
│  │  │  │  ├─ dsp-pan-2d-stereo-anim.gif
│  │  │  │  ├─ dsp-pan-2d-stereo.svg
│  │  │  │  ├─ dsp-pan-2d-surround-anim.gif
│  │  │  │  ├─ dsp-pan-2d-surround-direction-anim.gif
│  │  │  │  ├─ dsp-pan-2d-surround-discrete-anim.gif
│  │  │  │  ├─ dsp-pan-2d-surround-discretesep-anim.gif
│  │  │  │  ├─ dsp-pan-2d-surround-extent-5ch.png
│  │  │  │  ├─ dsp-pan-2d-surround-height-714down.gif
│  │  │  │  ├─ dsp-pan-2d-surround-height-714up.gif
│  │  │  │  ├─ dsp-pan-2d-surround-height.gif
│  │  │  │  ├─ dsp-pan-2d-surround-rotate-anim.gif
│  │  │  │  ├─ dsp-pan-2d.png
│  │  │  │  ├─ dsp-pan-2d.svg
│  │  │  │  ├─ dsp-pan-3d-extent-off.gif
│  │  │  │  ├─ dsp-pan-3d-position.svg
│  │  │  │  ├─ dsp-pan-3d-rolloff-custom.svg
│  │  │  │  ├─ dsp-pan-3d-rolloff-inverse.svg
│  │  │  │  ├─ dsp-pan-3d-rolloff-invtaper.svg
│  │  │  │  ├─ dsp-pan-3d-rolloff-linear.svg
│  │  │  │  ├─ dsp-pan-3d-rolloff-linsquared.svg
│  │  │  │  ├─ dsp-pan-3d-surround-minextent.gif
│  │  │  │  ├─ dsp-pan-3d-surround-soundsize.gif
│  │  │  │  ├─ dsp-pan-general-enabledspeakers.gif
│  │  │  │  ├─ dsp-send-return.svg
│  │  │  │  ├─ dsp-sfxreverb.svg
│  │  │  │  ├─ dsp-threeeq.svg
│  │  │  │  ├─ dsp-transceiver.svg
│  │  │  │  ├─ dspnet-img001.png
│  │  │  │  ├─ dspnet-img002.png
│  │  │  │  ├─ dspnet-img003.png
│  │  │  │  ├─ dspnet-img004.png
│  │  │  │  ├─ dspnet-img005.png
│  │  │  │  ├─ dspnet-img006.png
│  │  │  │  ├─ dspnet-img007.png
│  │  │  │  ├─ dspnet-img008.png
│  │  │  │  ├─ dspnet-img009.png
│  │  │  │  ├─ dspnet-img010.png
│  │  │  │  ├─ dspnet-img011.png
│  │  │  │  ├─ dspnet-img012.png
│  │  │  │  ├─ dspnet-img013.png
│  │  │  │  ├─ dspnet-img014.png
│  │  │  │  ├─ dspnet-img015.png
│  │  │  │  ├─ mpeg-frames.png
│  │  │  │  ├─ multi-channel-mpeg.png
│  │  │  │  ├─ object_spatializer_effect_diagram.png
│  │  │  │  ├─ samples-bytes-milliseconds.png
│  │  │  │  ├─ studio-bank-layout.png
│  │  │  │  ├─ studio-thread-async.png
│  │  │  │  ├─ studio-thread-sync.png
│  │  │  │  └─ virtual-dspgraph.png
│  │  │  ├─ platforms-android.html
│  │  │  ├─ platforms-html5.html
│  │  │  ├─ platforms-ios.html
│  │  │  ├─ platforms-linux.html
│  │  │  ├─ platforms-mac.html
│  │  │  ├─ platforms-openharmony.html
│  │  │  ├─ platforms-uwp.html
│  │  │  ├─ platforms-win.html
│  │  │  ├─ platforms.html
│  │  │  ├─ plugin-api-codec.html
│  │  │  ├─ plugin-api-dsp.html
│  │  │  ├─ plugin-api-output.html
│  │  │  ├─ plugin-api.html
│  │  │  ├─ scripts
│  │  │  │  └─ language-selector.js
│  │  │  ├─ studio-api-bank.html
│  │  │  ├─ studio-api-bus.html
│  │  │  ├─ studio-api-commandreplay.html
│  │  │  ├─ studio-api-common.html
│  │  │  ├─ studio-api-eventdescription.html
│  │  │  ├─ studio-api-eventinstance.html
│  │  │  ├─ studio-api-system.html
│  │  │  ├─ studio-api-vca.html
│  │  │  ├─ studio-api.html
│  │  │  ├─ studio-guide.html
│  │  │  ├─ style
│  │  │  │  ├─ DINWeb-Medium.woff
│  │  │  │  ├─ DINWeb.woff
│  │  │  │  ├─ code_highlight.css
│  │  │  │  └─ docs.css
│  │  │  ├─ troubleshooting.html
│  │  │  ├─ welcome-revision-history.html
│  │  │  ├─ welcome-whats-new-110.html
│  │  │  ├─ welcome-whats-new-200.html
│  │  │  ├─ welcome-whats-new-201.html
│  │  │  ├─ welcome-whats-new-202.html
│  │  │  ├─ welcome.html
│  │  │  ├─ white-papers-3d-reverb.html
│  │  │  ├─ white-papers-3d-sounds.html
│  │  │  ├─ white-papers-asynchronous-io.html
│  │  │  ├─ white-papers-cpu-performance.html
│  │  │  ├─ white-papers-dsp-architecture.html
│  │  │  ├─ white-papers-dsp-plugin-api.html
│  │  │  ├─ white-papers-getting-started.html
│  │  │  ├─ white-papers-handle-system.html
│  │  │  ├─ white-papers-memory-management.html
│  │  │  ├─ white-papers-non-blocking-sound-creation.html
│  │  │  ├─ white-papers-spatial-audio.html
│  │  │  ├─ white-papers-studio-3d-events.html
│  │  │  ├─ white-papers-studio-threads.html
│  │  │  ├─ white-papers-threads.html
│  │  │  ├─ white-papers-transitioning-from-fmodex.html
│  │  │  ├─ white-papers-using-multiple-reverbs.html
│  │  │  ├─ white-papers-virtual-voices.html
│  │  │  └─ white-papers.html
│  │  ├─ LICENSE.TXT
│  │  └─ revision.txt
│  └─ plugins
│     └─ resonance_audio
│        ├─ inc
│        │  └─ RoomProperties.h
│        ├─ lib
│        │  └─ libresonanceaudio.so
│        ├─ license.txt
│        └─ readme.txt
├─ imgui
│  └─ src
│     ├─ extras
│     │  ├─ FA6FreeSolidFontData.h
│     │  ├─ FontAwsome_LICENSE.txt
│     │  └─ IconsFontAwesome6.h
│     ├─ glfw3.h
│     ├─ imconfig.h
│     ├─ imgui.cpp
│     ├─ imgui.h
│     ├─ imgui_demo.cpp
│     ├─ imgui_draw.cpp
│     ├─ imgui_impl_glfw.cpp
│     ├─ imgui_impl_glfw.h
│     ├─ imgui_impl_opengl3.cpp
│     ├─ imgui_impl_opengl3.h
│     ├─ imgui_impl_opengl3_loader.h
│     ├─ imgui_impl_raylib.h
│     ├─ imgui_internal.h
│     ├─ imgui_tables.cpp
│     ├─ imgui_widgets.cpp
│     ├─ imstb_rectpack.h
│     ├─ imstb_textedit.h
│     ├─ imstb_truetype.h
│     ├─ rlImGui.cpp
│     ├─ rlImGui.h
│     └─ rlImGuiColors.h
├─ main.cpp
└─ src
   ├─ AlmondGE
   │  ├─ EntityManager.cpp
   │  └─ EntityManager.h
   ├─ CMP
   │  ├─ BombaComponent.h
   │  ├─ Entity.h
   │  ├─ FisicaComponent.h
   │  ├─ IAcomponent.h
   │  ├─ PowerupComponent.h
   │  ├─ RenderComponent.h
   │  └─ SoundComponent.h
   ├─ ENGINES
   │  ├─ AlmondSE
   │  │  ├─ AlmondSE.h
   │  │  ├─ FmodSoundEngine.cpp
   │  │  └─ FmodSoundEngine.h
   │  └─ GraphicEngine
   │     ├─ GUIButton.cpp
   │     ├─ GUIButton.h
   │     ├─ GUIManager.cpp
   │     ├─ GUIManager.h
   │     ├─ GUISprite.cpp
   │     ├─ GUISprite.h
   │     ├─ GUIcomponent.cpp
   │     ├─ GUIcomponent.h
   │     ├─ motorGrafico.cpp
   │     └─ motorGrafico.h
   ├─ GAME
   │  └─ Scenes
   │     ├─ ajustes.cpp
   │     ├─ ajustes.h
   │     ├─ escena.h
   │     ├─ gameOver.cpp
   │     ├─ gameOver.h
   │     ├─ intro.cpp
   │     ├─ intro.h
   │     ├─ juego.cpp
   │     ├─ juego.h
   │     ├─ menu.cpp
   │     ├─ menu.h
   │     ├─ pintura.cpp
   │     ├─ pintura.h
   │     ├─ sceneManager.cpp
   │     ├─ sceneManager.h
   │     ├─ seleccionJuego.cpp
   │     ├─ seleccionJuego.h
   │     ├─ win.cpp
   │     └─ win.h
   ├─ Sys
   │  ├─ BombSystem.cpp
   │  ├─ BombSystem.h
   │  ├─ EventSystem.cpp
   │  ├─ EventSystem.h
   │  ├─ FisicaControllers
   │  │  ├─ CollisionController.cpp
   │  │  ├─ CollisionController.h
   │  │  ├─ ExplosionController.cpp
   │  │  ├─ ExplosionController.h
   │  │  ├─ MovementController.cpp
   │  │  └─ MovementController.h
   │  ├─ FisicaSystem.cpp
   │  ├─ FisicaSystem.h
   │  ├─ GameplaySystem.cpp
   │  ├─ GameplaySystem.h
   │  ├─ IAsystem.cpp
   │  ├─ IAsystem.h
   │  ├─ InputSystem.cpp
   │  ├─ InputSystem.h
   │  ├─ MapSystem.cpp
   │  ├─ MapSystem.h
   │  ├─ RenderSystem.cpp
   │  ├─ RenderSystem.h
   │  ├─ SoundSystem.cpp
   │  └─ SoundSystem.h
   └─ utils
      ├─ Const.h
      ├─ Scheduler
      │  ├─ Scheduler.cpp
      │  ├─ Scheduler.h
      │  └─ task.h
      ├─ astar.cpp
      ├─ astar.h
      ├─ audioConfig.json
      ├─ graph.cpp
      ├─ graph.h
      ├─ json.hpp
      ├─ levelLoader.cpp
      ├─ levelLoader.h
      ├─ miColor.h
      ├─ miVector2.h
      ├─ miVector3.h
      ├─ niveles
      │  ├─ juan.json
      │  ├─ nivel1.json
      │  └─ prueba.json
      ├─ slotmap.hpp
      ├─ utility.cpp
      └─ utility.h

```