// Заготовка кольцевого буфера. Занятие 3.1.
//
// Скопируйте файл в `src/` и доведите до рабочего состояния. С этого момента
// он ваш: правьте что угодно, включая этот комментарий.
//
// ЧТО ЗДЕСЬ ЛЕЖИТ
//
// Публичный интерфейс целиком и ни одного тела. Интерфейс менять нельзя —
// против него собраны выданные тесты и выданный `ThresholdRule`. Всё
// остальное ваше: приватные поля, как считается физический индекс, как
// устроен итератор.
//
// ЗАДАНИЕ
//
// 1. Сделать буфер шаблоном `RingBuffer<T, N>`. Сейчас он хранит `Timestamp`,
//    а вместимость задана константой — так его хватило бы одному
//    `ThresholdRule` и никому больше: окно агента хранит не отметки времени.
//    `T` — параметр-тип, `N` — non-type параметр (лекция 8): размер попадает
//    в тип, поэтому `RingBuffer<int, 4>` и `RingBuffer<int, 64>` — разные
//    типы, и перепутать их нельзя.
// 2. Написать реализацию. Тела пишутся прямо здесь: шаблон нельзя разложить
//    на заголовок и `.cpp` — компилятору нужно тело в той единице трансляции,
//    где шаблон используется.
//
// Требования к поведению и границы, которые проверяются, — в постановке
// занятия.

#ifndef NANO_EDR_RING_BUFFER_H
#define NANO_EDR_RING_BUFFER_H

#include <array>
#include <cstddef>
#include <iterator>
#include <utility>

namespace nano_edr {

template <typename T, std::size_t N>
class RingBuffer {
 public:
    // Обход в логическом порядке — от самого старого к самому новому.
    //
    // Итератор минимальный: ровно то, что нужно range-based for. Как он
    // добирается до элементов буфера, решаете вы; приватной части здесь нет
    // намеренно.
    class Iterator {
     public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = const T*;
        using reference = const T&;

        Iterator() = default;

        Iterator(const RingBuffer* buffer, std::size_t index)
            : buffer_(buffer), index_(index) {}

        const T& operator*() const {
            return (*buffer_)[index_];
        }
        Iterator& operator++() {
            ++index_;
            return *this;
        }
        Iterator operator++(int) {
            Iterator copy = *this;
            ++index_;
            return copy;
        }
        bool operator==(const Iterator& other) const {
            return buffer_ == other.buffer_ && index_ == other.index_;
        }
        bool operator!=(const Iterator& other) const {
            return !(*this == other);
        }

     private:
        const RingBuffer* buffer_ = nullptr;
        std::size_t index_ = 0;
    };

    // Дописывает элемент. Если буфер полон, самый старый затирается — окно,
    // а не архив.
    void PushBack(const T& value) {
        if (full()) {
            head_ = (head_ + 1) % capacity();
        } else {
            ++size_;
        }
        buffer_[(head_ + size_ - 1) % capacity()] = value;
    }

    void PushBack(T&& value) {
        if (full()) {
            head_ = (head_ + 1) % capacity();
        } else {
            ++size_;
        }
        buffer_[(head_ + size_ - 1) % capacity()] = std::move(value);
    }

    void Clear() {
        size_ = 0;
        head_ = 0;
    }

    std::size_t size() const { return size_; }
    static constexpr std::size_t capacity() { return N; }
    bool empty() const { return size_ == 0; }
    bool full() const { return size_ == N; }

    // По логическому индексу: 0 — самый старый.
    const T& operator[](std::size_t index) const {
        return buffer_[(head_ + index) % capacity()];
    }

    // Самый новый элемент. Вызывать на пустом буфере нельзя — это ошибка
    // в коде вызывающего, а не случай, который надо обрабатывать.
    const T& back() const {
        return (*this)[size() - 1];
    }

    Iterator begin() const {
        return Iterator(this, 0);
    }
    Iterator end() const {
        return Iterator(this, size());
    }

 private:
    std::size_t size_ = 0;
    std::array<T, N> buffer_{};
    std::size_t head_ = 0;
};

}  // namespace nano_edr

#endif  // NANO_EDR_RING_BUFFER_H
