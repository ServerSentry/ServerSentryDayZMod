/**
    \file ServerSentryCombatState.c
    \brief Provides logging support for Combat state.
*/

/**
    \brief Stores runtime state for Combat.
*/
class ServerSentryCombatState
{
    /**
        \brief Instance state for last hit log ms.
    */
    protected int m_LastHitLogMs;
    /**
        \brief Instance state for last hit key.
    */
    protected string m_LastHitKey;
    /**
        \brief Indicates whether the killing callback was already emitted.
    */
    protected bool m_KillLogged;

    protected bool m_HasPreHitHealth;
    protected float m_PreHitHealth;
    protected int m_PreHitSimulationTime;
    protected int m_PreHitDamageType;
    protected EntityAI m_PreHitSource;
    protected int m_PreHitComponent;
    protected string m_PreHitZone;
    protected string m_PreHitAmmo;
    protected vector m_PreHitPosition;
    protected float m_PreHitSpeedCoef;

    /** \brief Saves a single pending measurement without keeping the engine's damage result alive. */
    void RecordPreHitHealth(EntityAI victim, int damageType, EntityAI source, int component, string damageZone, string ammo, vector modelPos, float speedCoef)
    {
        m_PreHitHealth = victim.GetHealth("", "Health");
        m_PreHitSimulationTime = victim.GetSimulationTimeStamp();
        m_PreHitDamageType = damageType;
        m_PreHitSource = source;
        m_PreHitComponent = component;
        m_PreHitZone = damageZone;
        m_PreHitAmmo = ammo;
        m_PreHitPosition = modelPos;
        m_PreHitSpeedCoef = speedCoef;
        m_HasPreHitHealth = true;
    }

    /** \brief Consumes the pending measurement only for a matching hit in the same simulation step. */
    float ConsumePreHitHealth(EntityAI victim, int damageType, EntityAI source, int component, string damageZone, string ammo, vector modelPos, float speedCoef)
    {
        if (!m_HasPreHitHealth)
            return ServerSentryCombat.UNKNOWN_TARGET_HEALTH_BEFORE;

        bool sameStep = victim.GetSimulationTimeStamp() == m_PreHitSimulationTime;
        bool sameSource = damageType == m_PreHitDamageType && source == m_PreHitSource && ammo == m_PreHitAmmo;
        bool sameImpact = component == m_PreHitComponent && damageZone == m_PreHitZone && modelPos == m_PreHitPosition && speedCoef == m_PreHitSpeedCoef;
        ClearPreHitHealth();
        if (sameStep && sameSource && sameImpact)
            return m_PreHitHealth;

        return ServerSentryCombat.UNKNOWN_TARGET_HEALTH_BEFORE;
    }

    /** \brief Discards a blocked or already consumed measurement. */
    void ClearPreHitHealth()
    {
        m_HasPreHitHealth = false;
        m_PreHitSource = null;
    }

    /**
        \brief Initializes a new ServerSentryCombatState instance.
    */
    void ServerSentryCombatState()
    {
        m_LastHitLogMs = 0;
        m_LastHitKey = "";
        m_KillLogged = false;
    }

    /**
        \brief Returns whether log hit.
        \param ctx \p action context containing request, target, and input data.
        \return \p true when the condition is satisfied; otherwise false.

        Deduplication is limited to callbacks with the same attacker, damage
        metadata, and identical target health transition. Legitimate rapid fire
        therefore remains visible even when several bullets hit the same zone.
    */
    bool ShouldLogHit(ServerSentryHitContext ctx)
    {
        if (!ctx || !GetGame())
        {
            return false;
        }

        if (ctx.isLethal)
        {
            if (m_KillLogged)
            {
                return false;
            }

            m_KillLogged = true;
            return true;
        }

        // Once the entity is dead, ignore any additional corpse callbacks.
        if (m_KillLogged)
        {
            return false;
        }

        string hitKey = BuildHitDedupKey(ctx);
        int nowMs = GetGame().GetTime();

        if (m_LastHitKey == hitKey && (nowMs - m_LastHitLogMs) <= ServerSentryDefaults.HitDedupWindowMs())
        {
            return false;
        }

        m_LastHitKey = hitKey;
        m_LastHitLogMs = nowMs;
        return true;
    }

    /**
        \brief Builds hit dedup key.
        \param ctx \p action context containing request, target, and input data.
        \return \p The resulting string value.
    */
    protected string BuildHitDedupKey(ServerSentryHitContext ctx)
    {
        string attackerKey = ctx.attacker.steamId;

        if (attackerKey == "")
        {
            attackerKey = ctx.attacker.bohemiaId;
        }

        if (attackerKey == "")
        {
            attackerKey = ctx.attacker.className;
        }

        if (attackerKey == "")
        {
            attackerKey = ctx.attacker.name;
        }

        string hitKey = attackerKey;
        hitKey += "|";
        hitKey += ctx.ammoType;
        hitKey += "|";
        hitKey += ctx.hitZone;
        hitKey += "|";
        hitKey += ctx.component.ToString();
        hitKey += "|";
        hitKey += ctx.damageType.ToString();
        hitKey += "|";
        hitKey += ctx.healthDamage.ToString();
        hitKey += "|";
        hitKey += ctx.bloodDamage.ToString();
        hitKey += "|";
        hitKey += ctx.shockDamage.ToString();
        hitKey += "|";
        hitKey += ctx.targetHealthBefore.ToString();
        hitKey += "|";
        hitKey += ctx.targetHealthAfter.ToString();
        hitKey += "|";

        if (ctx.isLethal)
        {
            hitKey += "1";
        }
        else
        {
            hitKey += "0";
        }

        return hitKey;
    }
};
