package msA.Engine;



//Wrapper for native library

public class game {

	static {
		try
		{
			
		  //System.loadLibrary("gnustl_shared");
		  System.loadLibrary("zip");
	      System.loadLibrary("msAUtil");
	      System.loadLibrary("msASound");
	      System.loadLibrary("msAGraphics");
	      System.loadLibrary("msAGui");
	      System.loadLibrary("msAPhysics");
	      System.loadLibrary("msAEngine");
	      System.loadLibrary("StreetRacing3D");
		}
	      catch(Exception ex)
		  {
		      ex.printStackTrace();
		      android.os.Process.killProcess(android.os.Process.myPid());
		  }
	  }
	



 /**
  * @param width the current view width
  * @param height the current view height
  */
  
  public static native void createApp(String appFilePath);
  
   
  
  
  public static native void init(int width, int height, float density);
  
  public static native void step();
  
  public static native void exit();
  
  public static native void surfaceCreated();
  
  public static native void setAppName(String name);
  
  public static native void updateInputManager( int action, int pid, float x, float y, float z);
  
  public static native void backPressed();
  
  public static native void pauseEngine();
  
  public static native void resumeEngine();
  
  
  
  
 
  
  public static native void startPlay();
  
  
  public static native void load();
  
  public static native void sendIntData(int index, int val);
  
  public static native void sendStringData(int index, String val);
  
  public static native void sendProductId(int index, String val);  
  
  public static native int getIntData(int index);
  
  public static native String getStringData(int index);
  
  public static native String getProductId(int index);
  
  public static native void sendFloatData(int index, float val);
  
  public static native float getFloatData(int index);
    
  public static native void sendPlateTexture(String plateText);

  public static native void sendNetwotkData(byte[] array, int size, String sender);
  
  public static native void sendAvatarTexture(byte[] jbIn, int size, String owner, String nick);
  
  public static native byte[] getNetwotkData(int index);
  
  public static native int getAchivementStatus(int index);
  
  public static native void sendAchivementStatus(int index, int val);
  
  
  
}
