#ifndef OBJECTPOOL_H
#define OBJECTPOOL_H

#include <memory>
#include <vector>
#include <unordered_map>
#include <type_traits>
#include "Object.h"

// オブジェクト プールは、すべてのゲーム内オブジェクトを管理するスペースであり、ゲームオブジェクトを保存、取得、生成ができる
class ObjectPool
{
public:
    // 対応オブジェクトを取得
    template <typename T, typename... Args>
    T* GetObjectFromPool(Item_Array_tag tag, Args&&... args)
    {
        // オブジェクトクラスを継承しなければならない
        static_assert(std::is_base_of<Object, T>::value, "T must inherit from Object");

        // 配列に対応するプールがいるかどうか、と使える物の数を判断する
        if (objectPools.find(tag) == objectPools.end())
            objectPools[tag] = std::vector<std::unique_ptr<Object>>(); // ないならそのプールを作る

        auto& pool = objectPools[tag]; // 対応するプールを見つけ出す

        for (auto& object : pool)       // プールの中に使用できるオブジェクトを探す
            if (!object->IsActive())
            {
                // オブジェクトを起動する
                object->Activate();
                // 動的型チェック
                T* typedObject = dynamic_cast<T*>(object.get());
                if (typedObject != nullptr)
                    return typedObject;    // オブジェクトプールに物をもらって、需要者にリターンする
            }

        // 使用できるオブジェクトがなければ、そのオブジェクトを新しい一つ創造する
        auto newObject = std::make_unique<T>(std::forward<Args>(args)...);
        T* result = newObject.get();
        pool.push_back(std::move(newObject));
        return result;
    }
    
    // オブジェクトをプールに配置する
    template <typename T>
    void PushObject(Item_Array_tag tag, T* object)
    {
        // オブジェクトクラスを継承しなければならない
        static_assert(std::is_base_of<Object, T>::value, "T must inherit from Object");

        objectPools[tag].push_back(std::unique_ptr<Object>(object));
    }

    // タグ名を通じて、オブジェクトを探す
    template <typename T>
    std::vector<T*> GetObjectsByTag(Item_Array_tag tag)
    {
        // オブジェクトクラスを継承しなければならない
        static_assert(std::is_base_of<Object, T>::value, "T must inherit from Object");

        std::vector<T*> result;

        auto pool = objectPools.find(tag);

        if (pool != objectPools.end())
            for (auto& object : pool->second)
                if (object->IsActive())
                {
                    T* typedObject = dynamic_cast<T*>(object.get());
                    if (typedObject != nullptr)
                        result.push_back(typedObject); // 使用中のオブジェクトだけリターンする
                }

        return result;
    }

    // タグ名を通じて、最初のオブジェクトを探す
    template <typename T>
    T* GetFirstObjectByTag(Item_Array_tag tag)
    {
        // オブジェクトクラスを継承しなければならない
        static_assert(std::is_base_of<Object, T>::value, "T must inherit from Object");

        auto pool = objectPools.find(tag);

        if (pool != objectPools.end())
            for (auto& object : pool->second)
                if (object->IsActive()) 
                {
                    T* typedObject = dynamic_cast<T*>(object.get());
                    if (typedObject != nullptr)
                        return typedObject;
                }

        return nullptr; // ポインターがない
    }

private:
    // オブジェクトプール主体
    std::unordered_map<Item_Array_tag, std::vector<std::unique_ptr<Object>>> objectPools;
};

#endif