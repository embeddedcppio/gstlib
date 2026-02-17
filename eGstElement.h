#ifndef __H_EGSTELEMENT_H__
#define __H_EGSTELEMENT_H__
#include <gst/app/gstappsink.h>
#include <gst/gst.h>

enum GstItemType:unsigned int
{
    GST_ITEM_GENERAL_ELEMENT_TYPE,
    GST_ITEM_FILESRC_ELEMENT_TYPE,
    GST_ITEM_HTTPSRC_ELEMENT_TYPE,
    GST_ITEM_RTPSRC_ELEMENT_TYPE,
    GST_ITEM_FACTORY_TYPE,
    GST_ITEM_PIPELINE_TYPE,
    GST_ITEM_BIN_TYPE,
    GST_ITEM_BUS_TYPE,
    GST_ITEM_TYPEFIND_ELEMENT_TYPE,
    GST_ITEM_MAX
};
template <GstItemType T> struct GstItemDataType
{
public:
    using value_type =GstElement;
};
template <> struct GstItemDataType<GST_ITEM_BIN_TYPE>
{
public:
    using value_type = GstBin;
  
};
template <> struct GstItemDataType<GST_ITEM_PIPELINE_TYPE>
{
public:
    using value_type = GstPipeline;
  
};

template <GstItemType T> class  GstItemBase
{
protected:
    GstItemDataType<T>::value_type * item = nullptr;
public:
    GstItemBase() = default;
    ~GstItemBase()
    {
        if( item != nullptr )
	    {
	        gst_object_unref(GST_OBJECT(item));
	    }
    }
    GstElement * get( void ) const noexcept
    {
	    return item;
    }
    GstElement * get( void ) noexcept
    {
        return item;
    }
    bool valid() const 
    {
	    return (item != nullptr);
    }
    GstItemBase( const GstItemBase&) = delete;
    GstItemBase& operator=(const GstItemBase&) = delete;
    GstItemBase(GstItemBase&& other) noexcept:item(other.item)
    {
        other.item = nullptr;
    }
    GstItemBase& operator=(GstItemBase&& other) noexcept
    {
        if( this != &other )
	    {
	        if( item != nullptr )
	        {
	            gst_object_unref(GST_OBJECT(item));
	        }
	        item       = other.item;
	        other.item = nullptr;
        }
	    return *this;
    } 
};

template <GstItemType T> struct GstElementfactory;
template <> class GstElementfactory<GST_ITEM_FILESRC_ELEMENT_TYPE>
{
public:
    inline static constexpr const char* factory = "filesrc";
};
template <typename T> struct GstProperty 
{
    const char * name;
    T value;
    void apply(GObject * obj) const
    {
	    g_object_set( obj, name, value, nullptr );
    }
};

template <GstItemType T> struct GstElementSetup
{
    template <typename ... props> static void config( GstElement * element, const props... prop)
    {
       (prop.apply(G_OBJECT(element)), ... );
    }
    static GstElement * create( const std::string& name )
    {
        return gst_element_factory_make(GstElementfactory<T>::factory, name.c_str());   
    }
};

template <GstItemType T> class GstItem : public GstItemBase<T>
{
public:
    void create( const std::string& name, const std::string& location )
    {
	if( this->item == nullptr )
	{	
        this->item = GstElementSetup<T>::create(name);
	    if( this->item == nullptr )
	    {
            throw std::runtime_error("Failed to create gstItem");
	    }
	    else
	    {
	        GstElementSetup<T>::config(this->item, GstProperty<std::string>{"location", location});
	    }   
	}
	else
	{
	   
	}
    }
 
};
template <> class GstItem<GST_ITEM_BIN_TYPE>:public GstItemBase<GST_ITEM_BIN_TYPE> 
{
public:
    void create( const std::string& name )
    {
        if( this->item == nullptr )
        {
            this->item = reinterpret_cast<GstBin *>( gst_bin_new(name.c_str()) );
            if( this->item == nullptr )
            {
                throw std::runtime_error( "Bin not created" );
            }
            else
            {
            }

        }
        else
        {
        }
    }

    template <GstItemType... T> void add_items( GstItem<T>... args )
    {
        gst_bin_add_many( this->item, args.item..., NULL );
    }
};
template <> class GstItem<GST_ITEM_PIPELINE_TYPE>:public GstItemBase<GST_ITEM_PIPELINE_TYPE>
{
public:
    void create( std::string name )
    {
	if( this->item == nullptr )
	{
	    this->item = gst_pipeline_new( name.c_str() );
	    if( this->item == nullptr )
	    {
	        throw std::runtime_error("pipeline not created");
	    }
        else
	    {

	    }
	}
	else
	{
	}
    }
    template <GstItemType... T> void add_items( GstItem<T>... args)
    {
	    gst_bin_add_many( GST_BIN(this->item), args.item..., NULL );
    }
};
#endif
