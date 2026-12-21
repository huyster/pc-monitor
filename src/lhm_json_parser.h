#pragma once
#include <ArduinoJson.h>

// Helper 1: Recursively find the exact node matching targetSensorId anywhere in the tree
inline JsonVariantConst findNodeBySensorId(JsonVariantConst node, const char* targetSensorId)
{
    if (!targetSensorId || node.isNull())
    {
        return JsonVariantConst();
    }
    else
    {
        const char* sensorId = node["SensorId"] | "";
        if (sensorId[0] != '\0' && strcmp(sensorId, targetSensorId) == 0)
        {
            return node;
        }
        else
        {
            JsonArrayConst children = node["Children"].as<JsonArrayConst>();
            if (!children.isNull())
            {
                for (JsonVariantConst child : children)
                {
                    JsonVariantConst found = findNodeBySensorId(child, targetSensorId);
                    if (!found.isNull())
                    {
                        return found;
                    }
                }
            }

            return JsonVariantConst();
        }
    }
}

// Helper 2: Find a direct or nested child node matching targetText
inline JsonVariantConst findChildByText(JsonVariantConst node, const char* targetText)
{
    if (!targetText || node.isNull())
    {
        return JsonVariantConst();
    }
    else
    {
        JsonArrayConst children = node["Children"].as<JsonArrayConst>();
        if (!children.isNull())
        {
            for (JsonVariantConst child : children)
            {
                const char* text = child["Text"] | "";
                if (strcmp(text, targetText) == 0)
                {
                    return child;
                }
                else
                {
                    JsonVariantConst found = findChildByText(child, targetText);
                    if (!found.isNull())
                    {
                        return found;
                    }
                }
            }
        }

        return JsonVariantConst();
    }
}

// Helper 3: Find hardware node whose child/grandchild sensors start with sensorPrefix (e.g., "/nvme/2")
inline JsonVariantConst findHardwareNodeByPrefix(JsonVariantConst node, const char* sensorPrefix)
{
    if (!sensorPrefix || node.isNull())
    {
        return JsonVariantConst();
    }
    else
    {
        JsonArrayConst children = node["Children"].as<JsonArrayConst>();
        if (!children.isNull())
        {
            size_t prefixLen = strlen(sensorPrefix);

            for (JsonVariantConst child : children)
            {
                JsonArrayConst grandChildren = child["Children"].as<JsonArrayConst>();
                if (!grandChildren.isNull())
                {
                    for (JsonVariantConst grandChild : grandChildren)
                    {
                        const char* sId = grandChild["SensorId"] | "";
                        if (strncmp(sId, sensorPrefix, prefixLen) == 0 && sId[prefixLen] == '/')
                        {
                            return node;
                        }
                    }
                }

                JsonVariantConst found = findHardwareNodeByPrefix(child, sensorPrefix);
                if (!found.isNull())
                {
                    return found;
                }
            }
        }

        return JsonVariantConst();
    }
}

inline const char* findHardwareNameByPrefix(JsonVariantConst node, const char* sensorPrefix)
{
    if (!sensorPrefix || node.isNull())
    {
        return nullptr;
    }
    else
    {
        JsonArrayConst children = node["Children"].as<JsonArrayConst>();
        if (!children.isNull())
        {
            size_t prefixLen = strlen(sensorPrefix);

            for (JsonVariantConst child : children)
            {
                // Check if any grandchild (leaf sensor) starts with sensorPrefix (e.g., "/nvme/2/")
                JsonArrayConst grandChildren = child["Children"].as<JsonArrayConst>();
                if (!grandChildren.isNull())
                {
                    for (JsonVariantConst grandChild : grandChildren)
                    {
                        const char* sId = grandChild["SensorId"] | "";
                        if (strncmp(sId, sensorPrefix, prefixLen) == 0 && sId[prefixLen] == '/')
                        {
                            return node["Text"].as<const char*>();
                        }
                    }
                }

                // Recurse down the tree
                const char* found = findHardwareNameByPrefix(child, sensorPrefix);
                if (found != nullptr)
                {
                    return found;
                }
            }
        }

        return nullptr;
    }
}

// Main function: Supports exact SensorId OR Hardware Prefix + Category + Item
inline const char* findSensorValue(
    JsonVariantConst root,
    const char* targetSensorId,
    const char* targetCategory = nullptr,
    const char* targetItem = nullptr
)
{
    if (!targetSensorId || root.isNull())
    {
        return nullptr;
    }
    else
    {
        // Mode 1: Exact SensorId lookup (no category provided)
        if (targetCategory == nullptr)
        {
            JsonVariantConst sensorNode = findNodeBySensorId(root, targetSensorId);
            if (sensorNode.isNull())
            {
                return nullptr;
            }
            else
            {
                return sensorNode["Value"].as<const char*>();
            }
        }
        else
        {
            // Mode 2: Hardware prefix (e.g. "/nvme/2") + Category ("Data") + Item ("Free Space")
            JsonVariantConst hwNode = findHardwareNodeByPrefix(root, targetSensorId);
            if (hwNode.isNull())
            {
                return nullptr;
            }
            else
            {
                JsonVariantConst categoryNode = findChildByText(hwNode, targetCategory);
                if (categoryNode.isNull())
                {
                    return nullptr;
                }
                else
                {
                    if (targetItem == nullptr)
                    {
                        return categoryNode["Value"].as<const char*>();
                    }
                    else
                    {
                        JsonVariantConst itemNode = findChildByText(categoryNode, targetItem);
                        if (itemNode.isNull())
                        {
                            return nullptr;
                        }
                        else
                        {
                            return itemNode["Value"].as<const char*>();
                        }
                    }
                }
            }
        }
    }
}