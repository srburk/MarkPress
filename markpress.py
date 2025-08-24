from pathlib import Path
import argparse
import yaml
import markdown
import string

from datetime import datetime

class Post():
    def __init__(self, slug: str, title: str, date: str, content: str, description=""):
        self.title = title
        self.slug = slug
        self.date = date
        self.description = description
        self.content = content
    def render_preview() -> str:
        return f"<article class='post'><h3>{post.date} | <a href='/{post.slug}'>{post.title} ↗</a></h3><p>{post.description}</p></article>"

class Project:
    def __init__(self, title: str, summary: str, link: str = ""):
        self.title = title
        self.summary = summary
        self.link = link

class MarkPress:
    
    def __init__(self, args, site_name, base_path="./", build_folder="build"):
        self.base_path = Path(base_path)
        self.site_name = site_name
        self.rendered_content_map = {}
        self.args = args
        self.build_folder = build_folder

    def render_html(self, template: str, content: str, frontmatter: dict={}) -> str:
        with open(f"{self.base_path}/templates/{template}_template.html", "r", encoding="utf-8") as f:
            template = f.read()
        formatter = string.Formatter()
        fields = [fname for _, fname, _, _ in formatter.parse(template) if fname]
        
        kwargs = {}
        for field in fields:
            if field == "content":
                kwargs[field] = content
            elif field in frontmatter:
                kwargs[field] = frontmatter[field]
            else:
                raise KeyError(f"Missing required field: {field}")
    
        rendered_content = template.format(**kwargs)
        return rendered_content
    
    # Build dynamic content for each and put in specific   
    def build_content(self, folder, render_page=True):
    
        
    
        for file_path in (self.base_path / folder).iterdir():
            if file_path.is_file() and file_path.suffix == ".md":
                with open(file_path, "r", encoding="utf-8") as f:
                    content = f.read()                        
                    try:
                        parts = content.split("---", 2)
                        if len(parts) <= 1:
                            raise ValueError("Missing YAML front matter")
                        frontmatter = yaml.safe_load(parts[1])
                        html = markdown.markdown(parts[2])
                        
                        if frontmatter.get("draft") and not self.args.allow_drafts:
                            print(f"Skipping draft: {frontmatter.get('title')}")
                            continue
                        
                        if folder in self.rendered_content_map:
                            self.rendered_content_map[folder].append(frontmatter)
                        else:
                            self.rendered_content_map[folder] = [frontmatter]
                        
                        if render_page:
                            # with base template for now
                            rendered_html = self.render_html(template=folder, content=html, frontmatter=frontmatter)
                            rendered_page = self.render_html(template="base", content=rendered_html, frontmatter = {
                                title: self.site_title,
                                copyright_date: str(datetime.now().year)
                            })
                            # write each to a different folder so github pages routes automatically
                            rendered_page_path = "{self.build_folder}/{file_path.stem}"
                            rendered_page_path.mkdir(exist_ok=True)
                            
                            with open(rendered_page_path / "index.html", "w", encoding="utf-8") as f:
                                f.write(rendered_page)
                        
                    except yaml.YAMLError as e:
                        print("YAML parsing error:", e)
                    except Exception as e:
                        print("Other error:", e)

if __name__ == "__main__":    
    parser = argparse.ArgumentParser(description="Static site generator")
    parser.add_argument(
        "--rss",
        action="store_true",
        help="Generate n RSS feed"
    )
    
    parser.add_argument(
        "--allow_drafts",
        action="store_true",
        help="Include draft pages"
    )

    args = parser.parse_args()
    
    if args.allow_drafts:
        print("⚠️ In draft mode")
    
    markpress = MarkPress(args, "Sam Burkhard", base_path="./test")
    markpress.build_content("posts") # template, section injection, in home page are all based on this name
    print(markpress.rendered_content_map)
#     markpress.build_content("projects", "projects", False)
    