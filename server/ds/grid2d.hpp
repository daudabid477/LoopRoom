#pragma once

#include <stdexcept>
#include <vector>

template <typename T>
class Grid2D {
private:
    int rows_;
    int cols_;
    std::vector<T> data_;

public:
    
    Grid2D(int rows, int cols, T default_val = T()) {
        if (rows <= 0 || cols <= 0) 
        {
            throw std::invalid_argument("Grid2D dimensions must be positive");
        }
        rows_ = rows;
        cols_ = cols;
        data_.assign(rows * cols, default_val);
    }

    int rows() const 
    { 
        return rows_; 
    }
    int cols() const 
    {
        return cols_;
    }

    int size() const 
    {
        return rows_ * cols_; 
    }

    const std::vector<T>& raw() const 
    { 
        return data_; 
    }



    bool in_bounds(int r, int c) const {
        return r >= 0 && r < rows_ && c >= 0 && c < cols_;
    }

    T get(int r, int c) const 
    {
        if(!in_bounds(r,c))
        {
            throw std::out_of_range("Grid2D::get out of bounds");
        }
        return data_[r * cols_ + c];
       
    }

   
    void set(int r, int c, const T& val) 
    {
        if(!in_bounds(r,c))
        {
            throw std::out_of_range("Grid2D:: set out of bounds");
        }

        data_[r * cols_ + c] = val;
    }

    
    void clear(const T& val = T()) {
        data_.assign(rows_*cols_, val);
    }
};