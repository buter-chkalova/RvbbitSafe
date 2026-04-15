// prompt_templates.h - Prompt templates for the LLM deception engine
#pragma once
#include <string>

const std::wstring HONEYFILE_PROMPT = L"Generate a plausible filename for a confidential financial document that would attract ransomware.";
const std::wstring DECOY_RESOURCE_PROMPT = L"Create a fake network share path that looks valuable.";