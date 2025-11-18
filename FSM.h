#ifndef FSM_H
#define FSM_H

#include <memory>
#include <unordered_map>
#include <string>
#include <functional>
#include "Character.h"

class Character;

// 状態基本クラス
template<typename T>
class State
{
public:
    State() { static_assert(std::is_base_of<Character, T>::value, "StateType must inherit from State<T>"); }
    virtual ~State() = default;

    virtual void OnEnter(T* owner) = 0; // 状態が始まる時
    virtual void OnExit(T* owner) = 0;  // 状態が終わる時
    virtual void Update(T* owner) = 0;  // 状態が使用中の時
    virtual void Draw(T* owner) = 0;    // 状態の描画
    virtual std::string GetName() const = 0;
    int StartCount{ 0 };
    int FrameNo{ 0 };
    int FrameTotalCount{ 0 };
};

// 有限状態機械
template<typename T>
class StateMachine
{

public:
    StateMachine() : m_owner(nullptr), m_currentState(nullptr) {}
    StateMachine(T* owner) : m_owner(owner), m_currentState(nullptr) {}

    // 状態管理
    template<typename StateType>
    void AddState(const std::string& stateName, std::unique_ptr<StateType> state)   // 状態を増加する
    {
        static_assert(std::is_base_of<State<T>, StateType>::value, "StateType must inherit from State<T>");
        m_states[stateName] = std::move(state);
    }
    void ChangeState(const std::string& stateName)   // 状態を変える
    {
        auto stateNext = m_states.find(stateName);
        if (stateNext != m_states.end())
        {
            if (m_currentState)
                m_currentState->OnExit(m_owner);

            m_currentState = stateNext->second.get();
            m_currentStateName = stateName;
            m_currentState->OnEnter(m_owner);
        }
    }

    // 状態の情報
    std::string GetCurrentStateName() const             { return m_currentStateName; }                          // 今の状態を確認する
    bool IsInState(const std::string& stateName) const  { return m_currentStateName == stateName; }             // 指定の状態にいるかどうかを判断する
    bool HasState(const std::string& stateName) const   { return m_states.find(stateName) != m_states.end(); }  // 指定の状態が持っているかどうかを判断する

    // 状態の更新と描画
    void Update(void)
    {
        if (m_currentState)
        {
            CheckTransitions(); // 更新前に状態の遷移をチェックする
            m_currentState->Update(m_owner);
        }
    }
    void Draw(void)
    {
        if (m_currentState)
            m_currentState->Draw(m_owner);
    }

    // 状態の遷移条件を増加する
    void AddTransition(const std::string& fromState, const std::string& toState, std::function<bool(T*)> condition)
    {
        // もしconditionを満足すれば、fromStateからtoStateに遷移する
        // std::functionは「Lambda式」と言う式で関数をカプセル化して、保存する変数です
        // こっちはのstd::function<bool(T*)>で状態遷移の判断条件を保存している
        m_transitions[fromState].push_back({ toState, condition });
    }
private:
    // 状態の遷移をチェックする
    void CheckTransitions()
    {
        auto it = m_transitions.find(m_currentStateName);
        if (it != m_transitions.end())
            for (const auto& transition : it->second)
                if (transition.condition(m_owner)) // std::function<bool(T*)>で判断する
                {
                    ChangeState(transition.toState);
                    break;
                }
    }
private:
    T* m_owner; // 状態の対象
    std::unordered_map<std::string, std::unique_ptr<State<T>>> m_states; // 状態を管理する容器
    State<T>* m_currentState;       // 今の状態
    std::string m_currentStateName; // 状態の名前
    // 状態の遷移をチェックするの構造体
    struct Transition
    {
        std::string toState;
        std::function<bool(T*)> condition;
    };
    std::unordered_map<std::string, std::vector<Transition>> m_transitions; // 状態の遷移条件を管理する容器
};
#endif