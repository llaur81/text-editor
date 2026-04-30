#ifndef TEXTBUFFER_CPP
#define TEXTBUFFER_CPP

#include <list>
#include <string>
// Uncomment the following line to use your List implementation
#include "List.hpp"
#include "TextBuffer.hpp"
using namespace std;

TextBuffer::TextBuffer(): data(),cursor(data.end()),row(1),column(0),index(0)
{}

  //MODIFIES: *this
  //EFFECTS:  Moves the cursor one position forward and returns true,
  //          unless the cursor is already at the past-the-end position,
  //          in which case this does nothing and returns false.
  //NOTE:     Your implementation must update the row, column, and index
  //          if appropriate to maintain all invariants.
   bool TextBuffer::forward(){
    if(cursor==data.end()){
      return false;
    }
    else{
      const char end='\n';
      if(*cursor==end){
        column=0;
        row++;
      }
      else{
        column++;
      }
      ++cursor;
      ++index;
      return true;

    }
  }

  //MODIFIES: *this
  //EFFECTS:  Moves the cursor one position backward and returns true,
  //          unless the cursor is already at the first character in
  //          the buffer, in which case this does nothing and returns false.
  //HINT:     Implement and use the private compute_column() member
  //          function to compute the column when moving left from the
  //          beginning of a line to the end of the previous one.
  //NOTE:     Your implementation must update the row, column, and index
  //          if appropriate to maintain all invariants.
  bool TextBuffer::backward(){
    if(cursor==data.begin()){
      return false;
    }
    else{
     --cursor;
      const char end='\n';
      if(*cursor==end){
        row--;
        column=compute_column();
      }
      else{
        column--;
      }
      --index;
      return true;

    }

    }

  

  //MODIFIES: *this
  //EFFECTS:  Inserts a character in the buffer before the cursor position.
  //          If the cursor is at the past-the-end position, this means the
  //          inserted character is the last character in the buffer.
  //          The cursor remains in the same place as before the insertion.
  //NOTE:     Your implementation must update the row, column, and index
  //          if appropriate to maintain all invariants.
   void TextBuffer:: insert(char c){
     if(cursor==data.end()){
      data.push_back(c);
    }
    else{
      data.insert(cursor,c);
      index++;
      if(!(c=='\n')){
        column++;

    }
    else{
      row++;
      column=0;
    }
  }
}

  //MODIFIES: *this
  //EFFECTS:  Removes the character from the buffer that is at the cursor and
  //          returns true, unless the cursor is at the past-the-end position,
  //          in which case this does nothing and returns false.
  //          The cursor will now point to the character that was after the
  //          deleted character, or the past-the-end position if the deleted
  //          character was the last one in the buffer.
  //NOTE:     Your implementation must update the row, column, and index
  //          if appropriate to maintain all invariants.
  bool TextBuffer:: remove(){
    if(cursor==data.end()) {
      return false;
    }
    if(*cursor=='\n') {
        row--;
        column=0;
    }
    else {
        column--;
    }
      index--;
      Iterator new_cursor=data.erase(cursor);
      cursor=new_cursor;
      return true;
  }
  
  //MODIFIES: *this
  //EFFECTS:  Moves the cursor to the start of the current row (column 0).
  //NOTE:     Your implementation must update the row, column, and index
  //          if appropriate to maintain all invariants.
   void TextBuffer:: move_to_row_start(){
    index=index-column;
    for(int i=column;i>0;i--){
      cursor--;
    }
    column=0;
    
  }

  //MODIFIES: *this
  //EFFECTS:  Moves the cursor to the end of the current row (the
  //          newline character that ends the row, or the past-the-end
  //          position if the row is the last one in the buffer).
  //NOTE:     Your implementation must update the row, column, and index
  void  TextBuffer::move_to_row_end(){
    Iterator i = cursor;
    for(;!(*i=='\n')&&!(i==data.end());i++){
      column++;
      index++;
    }
    cursor=i;


  }

  //REQUIRES: new_column >= 0
  //MODIFIES: *this
  //EFFECTS:  Moves the cursor to the given column in the current row,
  //          if it exists. If the row does not have that many columns,
  //          moves to the end of the row (the newline character that
  //          ends the row, or the past-the-end position if the row is
  //          the last one in the buffer).
  //NOTE:     Your implementation must update the row, column, and index
  //          if appropriate to maintain all invariants.
   void  TextBuffer::move_to_column(int new_column){
    assert(new_column>=0);
    // Checks if move-to column is current column
    if(column==new_column){
        return;
    }
    //Checks if 
    else if(column<new_column){
        int i=column;
        for(;i<new_column&&!(*cursor=='\n') &&!(cursor==data.end());i++){
            index++;
            cursor++;
        }
        column=i;
    }
    else if(column>new_column){
        int i=column;
        for(;i>new_column;i--) {
            cursor--;
            index--;
        }
        column=i;
    } 
  }

  //MODIFIES: *this
  //EFFECTS:  Moves the cursor to the previous row, retaining the
  //          current column if possible. If the previous row is
  //          shorter than the current column, moves to the end of the
  //          previous row (the newline character that ends the row).
  //          Does nothing if the cursor is already in the first row.
  //          Returns true if the position changed, or false if it did
  //          not (i.e. if the cursor was already in the first row).
  //NOTE:     Your implementation must update the row, column, and index
  //          if appropriate to maintain all invariants.
    bool  TextBuffer::up(){
        if (get_row() == 1) {
            return false;
        }
        else {
            int col_to_move_to = column;
            move_to_row_start();
            backward();
            move_to_row_start();
            move_to_column(col_to_move_to);
            row--;
            return true;
        }
    }

  //MODIFIES: *this
  //EFFECTS:  Moves the cursor to the next row, retaining the current
  //          column if possible. If the next row is shorter than the
  //          current column, moves to the end of the next row (the
  //          newline character that ends the row, or the past-the-end
  //          position if the row is the last one in the buffer). Does
  //          nothing if the cursor is already in the last row.
  //          Returns true if the position changed, or false if it did
  //          not (i.e. if the cursor was already in the last row).
  //NOTE:     Your implementation must update the row, column, and index
  //          if appropriate to maintain all invariants.
    bool TextBuffer:: down(){
        if (cursor == data.end()) {
            return false;
        }
        int col_to_move_to = column;
        move_to_row_end();
        if (get_index() == size()) {
            return false;
        }
        else {
            forward();
            move_to_column(col_to_move_to);
            row++;
            return true;
        }
    }

  //EFFECTS:  Returns whether the cursor is at the past-the-end position.
   bool  TextBuffer::is_at_end() const{
    if(cursor==data.end()){
      return true;
    }
    else{
      return false;
    }
  }

  //REQUIRES: the cursor is not at the past-the-end position
  //EFFECTS:  Returns the character at the current cursor
  char TextBuffer:: data_at_cursor() const{
    return *cursor;
  }
  
  //EFFECTS:  Returns the row of the character at the current cursor.
  int  TextBuffer::get_row() const{
    return row;
  }

  //EFFECTS:  Returns the column of the character at the current cursor.
  int TextBuffer:: get_column() const{
    return column;
  }

  //EFFECTS:  Returns the index of the character at the current cursor
  //          with respect to the entire contents. If the cursor is at
  //          the past-the-end position, returns size() as the index.
  int TextBuffer:: get_index() const{
    return index;
  }

  //EFFECTS:  Returns the number of characters in the buffer.
  int  TextBuffer::size() const{
    return data.size();
  }

  //EFFECTS:  Returns the contents of the text buffer as a string.
  //HINT: Implement this using the string constructor that takes a
  //      begin and end iterator. You may use this implementation:
  //        return std::string(data.begin(), data.end());
  std::string TextBuffer:: stringify() const{
      return std::string(data.begin(), data.end());

  }
    //EFFECTS: Computes the column of the cursor within the current row.
  //NOTE: This does not assume that the "column" member variable has
  //      a correct value (i.e. the row/column INVARIANT can be broken).
  int TextBuffer::compute_column() const{
    if (cursor == data.begin()) {
        return 0;
    }
    int num_column=0;
    Iterator prev = cursor;
    prev--;
    for(Iterator i=prev;!(*i=='\n');i--){
        num_column++;
        if (i == data.begin()) {
            break;
        }
    }
    return num_column;
  }


#endif // TEXTBUFFER_CPP