#pragma once

#include "utils.hpp"

// simple table so we have some way to store values behind a const char* / std::string key and dont have to do indexing or endless amount of variables

// if we ever feel like this has a big performance impact we can switch to a binary search instead of linear

// update to be static instead of deleting table and recopying it maybe?
// also make use on the assets.hpp so they are easier added instead of enum, could use that for menu options too tho then harder too use?

namespace utils
{
    template< typename T >
    struct entry
    {
        public:
            std::string key;
            T value;
    };

    template< typename T >
    struct table
    {
        private:
            size_t entry_count_ = 0;
            entry< T >* entries_; 

        public:
            void Insert(
                const char* key,
                T value
            ) {
                for( size_t idx = 0; idx < entry_count_; idx++ )
                {
                    if( ! strcmp( entries_[ idx ].key.c_str(), key ) )
                    {
                        entries_[ idx ].value = value;
                    
                        return;
                    }
                }

                entry< T >* new_entries = new entry< T >[ entry_count_ + 1 ];

                for ( size_t idx = 0; idx < entry_count_; idx++ ) 
                {
                    new_entries[ idx ] = entries_[ idx ];
                }

                new_entries[ entry_count_ ].key = key;
                new_entries[ entry_count_ ].value = value;

                delete[] entries_;
                entries_ = new_entries;
         
                entry_count_++;
            }
    
            T Get(
                const char* key
            ) {
                for( size_t idx = 0; idx < entry_count_; idx++ )
                {
                    if( ! strcmp( entries_[ idx ].key.c_str(), key ) )
                    {
                        return entries_[ idx ].value;
                    }
                }

                return NULL;
            }
    };
}