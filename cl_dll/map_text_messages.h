#pragma once
#ifndef MAP_TEXT_MESSAGES_H
#define MAP_TEXT_MESSAGES_H

#include <map>
#include <string>
#include "json_config.h"

struct MapTextMessage
{
	std::string title; // empty if the JSON entry had no "title"
	std::string text;
};

class MapTextMessages : public JSONConfig
{
protected:
	const char* Schema() const override;
	bool ReadFromDocument(const rapidjson::Document& document, const char* fileName) override;
public:
	const MapTextMessage* GetMessage(const char* messageId) const;
private:
	std::map<std::string, MapTextMessage> messages;
};

#endif
