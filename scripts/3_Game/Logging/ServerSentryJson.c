/**
	\file ServerSentryJson.c
	\brief Provides logging support for JSON.
*/

/**
	\brief Provides ServerSentry behavior for JSON.
*/
class ServerSentryJson
{
    /** \brief Writes unknown pre-hit health as JSON null while keeping measured health numeric. */
    static bool MakeEventData(ServerSentryEvent ev, out string json, out string error)
    {
        if (!JsonFileLoader<ServerSentryEvent>.MakeData(ev, json, error, false) || json == "")
            return false;

        if (!ev.combat || ev.combat.targetHealthBefore != ServerSentryCombat.UNKNOWN_TARGET_HEALTH_BEFORE)
            return true;

        // The native serializer has no nullable float. Replace only this generated
        // property, regardless of how the serializer formats the numeric marker.
        string property = "\"targetHealthBefore\"";
        int start = json.IndexOf(property);
        if (start >= 0)
        {
            int end = json.IndexOfFrom(start, ",");
            int objectEnd = json.IndexOfFrom(start, "}");
            if (end < 0 || (objectEnd >= 0 && objectEnd < end))
                end = objectEnd;

            if (end > start)
                json.Replace(json.Substring(start, end - start), property + ":null");
        }

        return true;
    }

    /**
    	\brief Processes the empty object operation.
    	\return \p The resulting string value.
    */
    static string EmptyObject()
    {
        return "{}";
    }


    /**
    	\brief Processes the make dropped events data operation.
    	\param droppedCount \p dropped count used by the operation.
    	\return \p The resulting string value.
    */
    static string MakeDroppedEventsData(int droppedCount)
    {
        ServerSentryDroppedEventsData data = new ServerSentryDroppedEventsData();
        data.dropped = droppedCount;

        string json;
        string error;
        if (JsonFileLoader<ServerSentryDroppedEventsData>.MakeData(data, json, error, false) && json != "")
        {
            return json;
        }

        Print("[ServerSentry] Failed to serialize dropped-events data: " + error);
        return EmptyObject();
    }

    /**
    	\brief Processes the make item move data operation.
    	\param data \p data processed by the operation.
    	\return \p The resulting string value.
    */
    static string MakeItemMoveData(ServerSentryItemMoveData data)
    {
        if (!data)
        {
            return EmptyObject();
        }

        string json;
        string error;
        if (JsonFileLoader<ServerSentryItemMoveData>.MakeData(data, json, error, false) && json != "")
        {
            return json;
        }

        Print("[ServerSentry] Failed to serialize item move data: " + error);
        return EmptyObject();
    }

    /**
    	\brief Processes the make build action data operation.
    	\param data \p data processed by the operation.
    	\return \p The resulting string value.
    */
    static string MakeBuildActionData(ServerSentryBuildActionData data)
    {
        if (!data)
        {
            return EmptyObject();
        }

        string json;
        string error;
        if (JsonFileLoader<ServerSentryBuildActionData>.MakeData(data, json, error, false) && json != "")
        {
            return json;
        }

        Print("[ServerSentry] Failed to serialize build action data: " + error);
        return EmptyObject();
    }



    /**
    	\brief Processes the make market transaction data operation.
    	\param data \p data processed by the operation.
    	\return \p The resulting string value.
    */
    static string MakeMarketTransactionData(ServerSentryMarketTransactionData data)
    {
        if (!data)
        {
            return EmptyObject();
        }

        string json;
        string error;
        if (JsonFileLoader<ServerSentryMarketTransactionData>.MakeData(data, json, error, false) && json != "")
        {
            return json;
        }

        Print("[ServerSentry] Failed to serialize market transaction data: " + error);
        return EmptyObject();
    }

};
