#include "map_text_messages.h"

#include "json_utils.h"

using namespace rapidjson;

const char mapTextMessagesSchema[] = R"(
{
	"type": "object",
	"additionalProperties": {
		"type": "object",
		"properties": {
			"title": {
				"type": "string"
			},
			"text": {
				"type": "string"
			}
		},
		"required": ["text"],
		"additionalProperties": false
	}
}
)";

const char* MapTextMessages::Schema() const
{
	return mapTextMessagesSchema;
}

bool MapTextMessages::ReadFromDocument(const rapidjson::Document& document, const char* fileName)
{
	messages.clear();
	for (auto it = document.MemberBegin(); it != document.MemberEnd(); ++it)
	{
		MapTextMessage message;
		UpdatePropertyFromJson(message.title, it->value, "title");
		UpdatePropertyFromJson(message.text, it->value, "text");
		messages.emplace(it->name.GetString(), std::move(message));
	}
	return true;
}

const MapTextMessage* MapTextMessages::GetMessage(const char* messageId) const
{
	auto it = messages.find(messageId);
	if (it != messages.end())
		return &it->second;
	return nullptr;
}
